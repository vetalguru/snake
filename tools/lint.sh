#!/usr/bin/env bash
# Runs every linter over the sources. Any finding is an error.
#
# Usage: tools/lint.sh [build directory with compile_commands.json]
# The directory must be configured with clang and with -DSNAKE_BUILD_TESTS=ON, so that all files are in it,
# and built, because the generated code is needed too.
set -euo pipefail
cd "$(dirname "$0")/.."
build="${1:-build}"

mapfile -t sources < <(git ls-files '*.cpp')
mapfile -t all < <(git ls-files '*.cpp' '*.h')

echo "clang-format"
clang-format-18 --dry-run -Werror "${all[@]}"

echo "cppcheck"
cppcheck --enable=warning,style,performance,portability --std=c++17 --library=googletest --library=qt \
    --inline-suppr --suppress=missingIncludeSystem --suppress=useStlAlgorithm -DSNAKE_VERSION='""' \
    --error-exitcode=1 --quiet -I src "${sources[@]}"

echo "clang-tidy"
printf '%s\n' "${sources[@]}" | xargs -P "$(nproc)" -n 1 clang-tidy-18 --quiet -p "$build"

echo "shellcheck"
git ls-files '*.sh' | xargs shellcheck

echo "yamllint"
git ls-files '*.yml' .yamllint | xargs yamllint --strict

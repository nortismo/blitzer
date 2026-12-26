#!/usr/bin/env bash
# All automatic checks, used locally and by the pipeline. See docs/development.md.
#
#   tools/check.sh lint          code, schematic, Markdown and commit messages
#   tools/check.sh lint-code     C format, static analysis, schematic against firmware
#   tools/check.sh lint-text [FROM]
#                                Markdown, and commits after FROM (default: origin/main)
#   tools/check.sh test          tests on the PC
#   tools/check.sh build         firmware
#   tools/check.sh housing       3D model of the housing: build, collisions, pictures
set -euo pipefail
cd "$(dirname "$0")/.."

lint_code() {
    local files
    mapfile -t files < <(git ls-files -co --exclude-standard -- \
        'main/*.[ch]' 'components/*.[ch]' 'test/*.[ch]' ':!components/ticket/fonts.c')
    clang-format --dry-run --Werror "${files[@]}"
    cppcheck --quiet --error-exitcode=1 --std=c11 --inline-suppr \
        --enable=warning,style,performance,portability "${files[@]}"
    tools/draw_schematic.py --check
}

lint_text() {
    npx --no-install markdownlint-cli2
    local from=${1:-origin/main}
    if [[ -n $(git rev-list "$from..HEAD") ]]; then
        npx --no-install commitlint --from "$from" --to HEAD --verbose
    fi
}

run_tests() {
    cmake -S test/host -B test/host/build -G Ninja
    cmake --build test/host/build
    ctest --test-dir test/host/build --output-on-failure
    tools/preview_ticket.py --out test/host/build/ticket.png
}

check_housing() {
    # OpenSCAD draws pictures only with a display, so start a virtual one if there is none.
    if [[ -n ${DISPLAY:-} ]]; then
        tools/check_housing.py
    else
        xvfb-run --auto-servernum tools/check_housing.py
    fi
}

case "${1:-}" in
    lint) lint_code && lint_text ;;
    lint-code) lint_code ;;
    lint-text) lint_text "${2:-}" ;;
    test) run_tests ;;
    build) idf.py build ;;
    housing) check_housing ;;
    *) sed -n '2,/^set/{/^set/d;s/^# \{0,1\}//;p}' "$0"; exit 2 ;;
esac

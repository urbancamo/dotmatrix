#!/bin/sh
# Test harness for tools/pbm2sixel.py. Each case in tests/sixel-cases/ is
#
#   <name>.pbm or <name>.ppm   input image
#   <name>.args                optional; flags for pbm2sixel (e.g. --colour)
#   <name>.six                 expected output, byte for byte
#
# Usage (from project root):  make test
#         or                  cd tests && sh ./run-sixel.sh

set -u

CASE_DIR=${CASE_DIR:-sixel-cases}
P2S=${P2S:-../tools/pbm2sixel.py}

if ! command -v python3 >/dev/null 2>&1; then
    echo "SKIP  pbm2sixel tests: python3 not found"
    exit 0
fi

PASS=0
FAIL=0
tmp=$(mktemp ./sixel-test.XXXXXX) || exit 2
trap 'rm -f "$tmp"' EXIT

for img in "$CASE_DIR"/*.pbm "$CASE_DIR"/*.ppm; do
    [ -f "$img" ] || continue
    name=${img%.*}
    args=""
    [ -f "$name.args" ] && args=$(cat "$name.args")
    # shellcheck disable=SC2086
    if python3 "$P2S" $args "$img" > "$tmp" && cmp -s "$tmp" "$name.six"; then
        PASS=$((PASS+1))
        printf 'PASS  %s\n' "$(basename "$name")"
    else
        FAIL=$((FAIL+1))
        printf 'FAIL  %s\n' "$(basename "$name")"
    fi
done

# A PBM given to --colour must be refused.
if python3 "$P2S" --colour "$CASE_DIR/mono.pbm" >/dev/null 2>&1; then
    FAIL=$((FAIL+1))
    echo "FAIL  --colour with a PBM should be rejected"
else
    PASS=$((PASS+1))
    echo "PASS  --colour with a PBM rejected"
fi

echo
echo "Results: $PASS passed, $FAIL failed."
[ "$FAIL" -eq 0 ]

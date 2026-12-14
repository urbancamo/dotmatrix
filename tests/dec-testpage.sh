#!/bin/sh
# Print a test page of the DEC PPL2 commands decpp and decppmd use, for
# checking the DEC LA75 Plus by eye.
#
# Usage:
#     sh tests/dec-testpage.sh > /dev/lp0
#     sh tests/dec-testpage.sh | lp -d la75
#     COLOR=1 sh tests/dec-testpage.sh > /dev/lp0    # also try colours
#     (COLOUR=1 works too)
#
# Start with the printer in IBM Proprinter X24E mode (the parallel port's
# default): the first command, DECSTR, should switch it to DEC mode. If
# the page starts with junk such as "[!p", it did not.
#
# Each line says what you should see. Record the results in the
# "To confirm on the LA75 Plus" list in docs/dec-commands.md.
#
# DECPP / DECPPMD override the binaries (default: bin/ next to this
# script). The page is about 1.5 sheets long at 6 lpi.

set -eu

here=$(cd "$(dirname "$0")" && pwd)
P=${DECPP:-$here/../bin/decpp}
MD=${DECPPMD:-$here/../bin/decppmd}

for b in "$P" "$MD"; do
    if [ ! -x "$b" ]; then
        printf 'FATAL: %s is not executable; build first with `make`.\n' "$b" >&2
        exit 2
    fi
done

# say TEXT...  -- print one line of text ending in CR LF.
say() { "$P" --text "$*" --cr --lf; }
blank() { "$P" --cr --lf; }

# sg CHARS -- print CHARS from G2 (DEC Special Graphics), one SS2 per
# character; spaces stay plain spaces.
sg() {
    hex=$(printf '%s' "$1" | od -An -tx1 -v | awk '{
        for (i = 1; i <= NF; i++) printf "%s ", ($i == "20" ? "20" : "1b 4e " $i)
    }')
    "$P" --raw "$hex"
}

# Known state, as decppmd's prologue: DECSTR, attributes off, LF and CR
# do only that, ASCII in G0/GL, ISO Latin-1 in G1/GR, DEC Special
# Graphics in G2, DEC Technical in G3, LQ, 10 cpi, 6 lpi.
"$P" --init --attrs-off --lnm off --crnlm off \
     --designate 0,B --ls0 --charset ISO-8859-1 \
     --designate 2,0 --designate '3,>' \
     --quality lq --cpi 10 --lpi 6

"$P" --bold on; say "DEC PPL2 TEST PAGE (decpp, decppmd)"; "$P" --bold off
say "If you can read this cleanly, DECSTR switched the printer to DEC mode."
blank

# --- ruler, used by the pitch and margin tests ---
say "Ruler at 10 cpi (80 columns):"
say "1234567890123456789012345678901234567890123456789012345678901234567890123456789X"
blank

# --- pitch: each bar is 2 inches long, ruler columns 1-20 (DECSHORP) ---
say "Pitch: each [---] bar below should span ruler columns 1 to 20 (2 inches)."
bar() { # bar CPI LENGTH
    "$P" --cpi "$1"
    line="["; i=2; while [ "$i" -lt "$2" ]; do line="$line-"; i=$((i+1)); done
    "$P" --text "$line]" --cpi 10 --text "  $1 cpi ($2 chars)" --cr --lf
}
bar 10 20; bar 12 24; bar 13 26; bar 15 30; bar 16 33; bar 17 34; bar 18 36
blank

# --- expanded pitch = double width ---
say "Expanded: each letter should be double width, A..J spanning columns 1-20."
"$P" --expanded 10 --text "ABCDEFGHIJ" --cpi 10 --text "  (5 cpi)" --cr --lf
"$P" --expanded 12 --text "ABCDEFGHIJKL" --cpi 10 --text "  (6 cpi)" --cr --lf
say "Mid-line pitch change: the X should sit exactly under ruler column 21."
"$P" --text "1234567890" --cpi 17 --text "abcdefghijklmnopq" --cpi 10 --text "X" --cr --lf
blank

# --- quality (DECDEN) ---
"$P" --quality draft; say "DECDEN 1 draft: The quick brown fox jumps over the lazy dog."
"$P" --quality lq;    say "DECDEN 2 LQ:    The quick brown fox jumps over the lazy dog."
"$P" --quality nlq;   say "DECDEN 3 NLQ:   The quick brown fox jumps over the lazy dog."
"$P" --quality lq
say "  ^ Note whether NLQ looks different from LQ."
blank

# --- attributes (SGR) ---
on_off() { # on_off OPTION LABEL TEXT
    "$P" --text "$2: " "$1" on --text "$3" "$1" off --cr --lf
}
on_off --bold             "Bold (SGR 1)"              "emphasised"
on_off --italic           "Slant (SGR 3)"             "slanted, like italic"
on_off --underline        "Underline (SGR 4)"         "underlined"
on_off --double-underline "Double underline (SGR 21)" "two lines under this"
on_off --strike           "Strike-through (SGR 9)"    "struck through"
on_off --overline         "Overline (SGR 53)"         "line above this"
"$P" --text "Script (SGR ?5, ?4): H" --script sub --text "2" --script none \
     --text "O and E=mc" --script super --text "2" --script none --cr --lf
"$P" --text "Combined: " --bold on --italic on --double-underline on \
     --text "bold slanted double-underlined" --attrs-off --cr --lf
"$P" --text "Underline then link: " --underline on --text "under " \
     --double-underline on --text "double" --double-underline off \
     --underline on --text " under again" --underline off --cr --lf
blank

# --- DEC Special Graphics via SS2: lines should join, no gaps ---
say "DEC Special Graphics (SS2) at 6 lpi: the box lines should join up,"
say "across and down, with no gaps:"
sg "  lqqqqqwqqqqqk"; blank
sg "  x     x     x"; blank
sg "  tqqqqqnqqqqqu"; blank
sg "  x     x     x"; blank
sg "  mqqqqqvqqqqqj"; blank
"$P" --text "  Scan lines 1 3 5 7 9, top to bottom: "; sg "opqrs"; "$P" --cr --lf
"$P" --text "  Also: "; sg "\`a f g y z { | } ~"; "$P" --text "  (diamond checker deg +- <= >= pi != pound dot)" --cr --lf
blank

# --- margins (DECSLRM), with pitch changes ---
say "Margins: the next lines should all start under ruler column 11"
say "(DECSLRM 11;70 at 10 cpi, re-sent as 13;84 after DECSHORP 12 cpi):"
"$P" --margins 11,70
say "10 cpi inside the margins."
"$P" --cpi 12 --margins 13,84
say "12 cpi after re-sending DECSLRM: same left edge as the line above."
"$P" --cpi 10 --margins 11,70
say "10 cpi again, margins re-sent."
"$P" --cpi 12
say "12 cpi WITHOUT re-sending: DECSHORP reset the margins, so column 1."
"$P" --cpi 10
blank

# --- colour (needs a colour ribbon; SGR 30-39) ---
if [ "${COLOUR:-${COLOR:-0}}" = 1 ]; then
    "$P" --text "Colour: "
    for c in 31:red 32:green 33:yellow 34:blue 35:magenta 36:cyan; do
        n=${c%%:*}
        "$P" --raw "1b 5b $(printf '%s' "$n" | od -An -tx1 | tr -d ' \n') 6d" --text "${c#*:} "
    done
    "$P" --raw "1b 5b 33 39 6d" --cr --lf
    "$P" --colour cyan --text "Cyan, " --colour black --text "then black (SGR 30)" --cr --lf
    "$P" --colour cyan --text "Cyan, " --raw "1b 5b 33 39 6d" --text "then black (SGR 39)" --cr --lf
    "$MD" --no-init --no-ff --colour <<'EOF'
## decppmd --colour: green heading, [cyan link](x), green again

Body text in black with a [cyan link](x).
EOF
    blank
fi

# --- decppmd: the renderer's own mapping ---
say "The rest is Markdown rendered by decppmd --no-init --no-ff:"
blank
"$MD" --no-init --no-ff <<'EOF'
# Heading 1: double width, bold

## Heading 2: the same (no double height)

### Heading 3: bold, underlined, with [a link](https://example.com) inside, all level

Body text with *emphasis*, **strong**, ~~deleted~~, `inline code` and a
[link](https://example.com), which is double-underlined.

Latin-1 through G1/GR: é è ê ñ ü ß ç ø å æ © ® ° ± £ ½ ¿ ¡

DEC Technical (SS3), with ≤ ≥ ≠ π from Special Graphics (SS2):
← ↑ → ↓ ⇒ ⇔ ≤ ≥ ≠ ≡ √ ∑ ∫ ∞ ∂ ∇ ∴ ÷ ×

Greek: α β γ δ ε ζ η θ ι κ λ ν ξ π ρ σ τ υ φ χ ψ ω Γ Δ Θ Λ Π Σ Φ Ψ Ω

Box drawing from Markdown, one column each:

    ┌────────┬────────┐
    │ code   │ block  │
    ├────────┼────────┤
    │ 17.1   │ cpi    │
    └────────┴────────┘

| Table | Arrows | Maths      |
|-------|--------|------------|
| one   | ← →    | x ≤ y      |
| two   | ↑ ↓    | ∑ α ≠ π    |

Not in any set, so iconv falls back: ☃ ✓
EOF

blank
say "End of test page. The printer is left in DEC mode;"
say "send decpp --protocol ibm to switch back to X24E."
"$P" --attrs-off --ff

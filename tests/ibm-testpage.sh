#!/bin/sh
# Print a one-page test of every ibmpp command, for checking an IBM
# Proprinter X24E printer (the DEC LA75 Plus) by eye.
#
# Usage:
#     sh tests/ibm-testpage.sh > /dev/lp0
#     sh tests/ibm-testpage.sh | lp -d la75
#     COLOR=1 sh tests/ibm-testpage.sh > /dev/lp0    # also test colours
#     (COLOUR=1 works too)
#
# Each line says what you should see. Record the results in the
# "To confirm on the LA75 Plus" table in docs/ibm-commands.md.
#
# IBMPP overrides the binary (default: bin/ibmpp next to this script).

set -eu

here=$(cd "$(dirname "$0")" && pwd)
P=${IBMPP:-$here/../bin/ibmpp}

if [ ! -x "$P" ]; then
    printf 'FATAL: %s is not executable; build first with `make`.\n' "$P" >&2
    exit 2
fi

# say TEXT...  -- print one line of text ending in CR LF.
say() { "$P" --text "$*" --cr --lf; }
blank() { "$P" --cr --lf; }

# Known state: set-up defaults, no auto LF, LQ 10 cpi, 6 lpi.
"$P" --init --auto-lf off --print-mode lq,10 --lpi 6 --char-set 2

"$P" --bold on; say "IBM PROPRINTER X24E TEST PAGE (ibmpp)"; "$P" --bold off
say "Each line names a command and describes what it should look like."
blank

# --- column ruler, used by the pitch and margin tests ---
say "Ruler at 10 cpi (80 columns):"
say "1234567890123456789012345678901234567890123456789012345678901234567890123456789X"

# --- pitch (Tables D-2, D-5) ---
"$P" --cpi 12; say "12 cpi: this line is narrower than the 10 cpi lines (ESC :)"
"$P" --cpi 17; say "17 cpi: this line is condensed, about 17 characters per inch (SI)"
"$P" --cpi 10; say "10 cpi: back to normal width (DC2)"
"$P" --proportional on; say "Proportional: letters have varying widths, iiii vs WWWW (ESC P 1)"
"$P" --proportional off
blank

# --- quality ---
"$P" --print-mode lq,10;    say "ESC I 02  LQ:    The quick brown fox jumps over the lazy dog."
"$P" --quality draft;      say "ESC H     Draft: The quick brown fox jumps over the lazy dog."
"$P" --quality lq;         say "ESC G     NLQ:   The quick brown fox jumps over the lazy dog."
say "  ^ NLQ should look the same as the LQ line above."
blank

# --- character style (Table D-5) ---
"$P" --text "Bold: "; "$P" --bold on; "$P" --text "emphasized"; "$P" --bold off; "$P" --cr --lf
"$P" --text "Underline: "; "$P" --underline on; "$P" --text "underlined"; "$P" --underline off; "$P" --cr --lf
"$P" --text "Overline: "; "$P" --overline on; "$P" --text "overlined"; "$P" --overline off; "$P" --cr --lf
"$P" --text "Script: H"; "$P" --script sub; "$P" --text "2"; "$P" --script none
"$P" --text "O and E=mc"; "$P" --script super; "$P" --text "2"; "$P" --script none; "$P" --cr --lf
"$P" --text "Double width: "; "$P" --double-width on; "$P" --text "WIDE"; "$P" --double-width off; "$P" --cr --lf
"$P" --double-width-line; say "SO: this whole line is double width"
say "Line above the double-height line."
"$P" --text "Double height: "; "$P" --double-height on; "$P" --text "TALL"; "$P" --double-height off; "$P" --cr --lf
say "Line below. Check TALL is twice the height and does not overlap these lines."
blank

# --- line spacing (Tables D-4, D-7) ---
"$P" --lpi 8;  say "8 lpi (ESC 0): these two lines are closer together"
               say "8 lpi (ESC 0): than the 6 lpi lines."
"$P" --line-spacing-216 36; say "36/216 (ESC 3): these two lines should be spaced"
                            say "36/216 (ESC 3): exactly like normal 6 lpi lines."
"$P" --lpi 6;  say "6 lpi (ESC A 12 ESC 2): normal spacing restored."
blank

# --- code pages (Table D-3); byte 9D is Yen in CP437, O-slash in CP850 ---
"$P" --code-page 850; "$P" --text "CP850, byte 9D should be O with a slash: "; "$P" --raw 9D; "$P" --cr --lf
"$P" --code-page 437; "$P" --text "CP437, byte 9D should be a Yen sign:     "; "$P" --raw 9D; "$P" --cr --lf
blank

# --- colour (needs a colour ribbon) ---
if [ "${COLOUR:-${COLOR:-0}}" = 1 ]; then
    for c in magenta cyan blue yellow red green; do
        "$P" --color "$c"; "$P" --text "$c "
    done
    "$P" --color black; "$P" --cr --lf
    blank
fi

# --- margins last, since the reset after them depends on the result ---
say "Margins 5,75 (ESC X): the next two lines start at ruler column 6 if"
say "margins count from 0, or column 5 if they count from 1:"
"$P" --margins 5,75
say "1234567890 <- margin test, left edge"
say "Text wraps at the right margin: abcdefghij abcdefghij abcdefghij abcdefghij abcdefghij"
"$P" --init --auto-lf off
say "End of test page."
"$P" --ff

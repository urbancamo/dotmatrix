#!/bin/sh
# Generate a plain-text companion for every test fixture in md-cases/:
#
#   <name>.hex  ->  <name>.txt
#
# The .txt file is the expected printer output with every ESC/P control
# sequence stripped, leaving only printable characters and newlines.
# It is a human-readable view of the fixture for spotting layout
# problems (column alignment, wrapping, indents) at a glance.
#
# Regenerate after changing any .hex fixture:
#     cd tests && sh ./gen-txt.sh
#
# The awk program walks the hex byte stream and applies the ESC/P
# grammar (see src/escp_codes.h) so that command parameter bytes are
# consumed along with their escape, not leaked into the text.

set -u
CASE_DIR=${CASE_DIR:-md-cases}
LC_ALL=C
export LC_ALL

for hex in "$CASE_DIR"/*.hex; do
    [ -f "$hex" ] || continue
    name=${hex%.hex}
    sed 's/#.*$//' "$hex" | tr 'A-F' 'a-f' | awk '
        function h2d(h) {
            return (index("0123456789abcdef", substr(h, 1, 1)) - 1) * 16 \
                 + (index("0123456789abcdef", substr(h, 2, 1)) - 1)
        }
        { for (f = 1; f <= NF; f++) tok[++n] = $f }
        END {
            # ESC commands taking one parameter byte (escp_emit3 users).
            one = "-WwSxkpq!3+AJjNlQRtUa"
            i = 1
            while (i <= n) {
                b = h2d(tok[i])
                if (b == 27) {              # ESC <cmd> [params]
                    cmd = sprintf("%c", h2d(tok[i + 1]))
                    i += 2
                    if (index(one, cmd))          i += 1
                    else if (cmd == "C")          i += (h2d(tok[i]) == 0) ? 2 : 1
                    else if (cmd == "$" || cmd == "\\") i += 2
                    else if (cmd == "D" || cmd == "B") {
                        while (i <= n && h2d(tok[i]) != 0) i++
                        i++
                    }
                    else if (cmd == "(") {   # ESC ( c nL nH <payload>
                        i += 3 + h2d(tok[i + 1]) + 256 * h2d(tok[i + 2])
                    }
                    continue
                }
                if (b == 10)                     printf "\n"
                else if (b >= 32 && b < 127)     printf "%c", b
                else if (b >= 160)               printf "?"
                    # non-ASCII printables (Latin-1 etc.) become "?" so the
                    # file stays pure ASCII but keeps its column widths
                i++                              # other control bytes dropped
            }
        }
    ' > "$name.txt"
done

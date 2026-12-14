#!/usr/bin/env python3
"""Print a DEC sixel graphics test page, for checking the LA75 Plus by eye.

Usage:
    python3 tests/dec-sixeltest.py > /dev/lp0
    python3 tests/dec-sixeltest.py | lp -d la75 -o raw
    python3 tests/dec-sixeltest.py --colour > /dev/lp0   # also try colours (or --color)

Start with the printer in either mode: DECSTR (ESC [ ! p) switches it to
DEC mode. Each test says what you should see. A ruler marks inches at
10 cpi; graphics that are indented start at column 21, the 2-inch mark.

The tests follow the PPL2 Programming Reference Manual chapter 5 (RM):
  1. Bit order: sixel bit 0 is the top pixel (RM 5.5.1).
  2. DECGRI repeat (!n), DECGCR ($) and the start position (RM 5.6.1).
  3. Ps1 grid macros 0-9 (RM Table 5-1): bar widths.
  4. Pn3 = 4 decipoints and DECGRA 1:1, i.e. 180 dpi: a 1-inch square.
  5. DECGRA 2:1: the same drawing, tall and thin.
  6. Grey ramp (4x4 ordered dither) at 180 dpi.
  7. A picture: the Mandelbrot set, 4 x 2.5 inches.
  8. (--color) DECGCI colours, for a colour ribbon.
Gross misses (nothing printed, junk text such as "Pq", wrong sizes) are
the things to note; small size errors may be the printer's grid fallbacks.
"""

import argparse
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from pbm2sixel import envelope, sixel_bands  # noqa: E402

ESC = b"\x1b"
CSI = ESC + b"["
INDENT = b" " * 20          # graphics start at column 21 = 2.0 in


def say(text=""):
    return text.encode("ascii") + b"\r\n"


def ruler():
    return say("".join(f"{i:<10}" for i in range(8)) + " inches") + say(("|" + "." * 9) * 8)


def blank(w, h):
    return [bytearray(w) for _ in range(h)]


def picture(rows, ps1=9, pn3=4, aspect=(1, 1)):
    """A bitmap as sixels; DECGNL after each band so text follows below."""
    w = len(rows[0])
    return envelope("".join(b + "-" for b in sixel_bands(rows, w)), ps1, pn3, aspect, (w, len(rows)))


def drawing(n, t):
    """n x n: border, both diagonals and an inscribed circle, lines t thick."""
    r = blank(n, n)
    c = (n - 1) / 2
    for y in range(n):
        for x in range(n):
            d = ((x - c) ** 2 + (y - c) ** 2) ** 0.5
            if (x < t or y < t or x >= n - t or y >= n - t
                    or abs(x - y) < t / 2 + 0.5 or abs(x + y - (n - 1)) < t / 2 + 0.5
                    or c - t * 2 <= d < c - t):
                r[y][x] = 1
    return r


def grey_ramp(patch=90, gap=10, steps=9):
    bayer = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]
    w = steps * (patch + gap)
    r = blank(w, patch)
    for s in range(steps):
        level = s * 16 // (steps - 1)            # 0..16 sixteenths black
        for y in range(patch):
            for x in range(patch):
                if bayer[y & 3][x & 3] < level:
                    r[y][s * (patch + gap) + x] = 1
    return r


def mandelbrot(w=720, h=450, maxiter=40):
    r = blank(w, h)
    x0, x1 = -2.2, 0.8
    sy = (x1 - x0) / w                           # square pixels
    for py in range(h):
        ci = (py - h / 2) * sy
        row = r[py]
        for px in range(w):
            cr = x0 + px * sy
            zr = zi = 0.0
            n = 0
            while n < maxiter and zr * zr + zi * zi <= 4.0:
                zr, zi = zr * zr - zi * zi + cr, 2 * zr * zi + ci
                n += 1
            if n == maxiter or (n >= 8 and (px + py) & 1 == 0) or (n >= 14 and px & 1 == 0):
                row[px] = 1                      # set black, halo at 50% and 75%
    return r


def page(color):
    out = []
    o = out.append

    # Known state: DECSTR, attributes off, LNM/DECCRNLM off, 10 cpi, 6 lpi, LQ.
    o(CSI + b"!p" + CSI + b"0m" + CSI + b"20l" + CSI + b"?40l"
      + CSI + b"1w" + CSI + b"1z" + CSI + b'2"z')
    o(CSI + b"1m" + say("DEC SIXEL GRAPHICS TEST PAGE") + CSI + b"22m")
    o(say("If you can read this, DECSTR switched the printer to DEC mode."))
    o(say())
    o(ruler())
    o(say())

    # 1. Bit order, Ps1 0 (the default grid every level 2 printer has).
    o(say("1. Bit order (Ps1 0): 1.0 in of short single-dot lines sloping down to"))
    o(say("   the right, like \\\\\\\\. Sloping up (////) = bit order reversed."))
    o(envelope("@ACGO_" * 22 + "--", 0, 0, None))
    o(say())

    # 2. DECGRI, DECGCR, start position.
    o(say("2. Three bars, each 1.0 in wide (Ps1 0), starting under the 2 in mark:"))
    o(say("   literal ~ x132; DECGRI !132~; top half, DECGCR $, bottom half."))
    o(say("   The third bar should be solid, not two half-height pieces side by side."))
    o(INDENT + envelope("~" * 132 + "--" + "!132~" + "--" + "!132F$!132w" + "--", 0, 0, None))
    o(say())

    # 3. Ps1 macros: 132 pixels wide, so width = 132 x grid / 660 in.
    o(say("3. Ps1 grid macros: each bar should end at the width shown, measured"))
    o(say("   from the 2 in mark (nominal sizes; the printer may round them)."))
    o(ruler())
    grid = [5, 5, 2, 3, 4, 5, 6, 7, 8, 9]
    for ps1, g in enumerate(grid):
        label = f"   Ps1 {ps1}: {g / 5:.1f} in"
        o(label.ljust(20).encode("ascii") + envelope("!132~-!132~-", ps1, 0, None) + b"\r\n")
    o(say())

    # 4. 180 dpi square.
    o(say("4. Pn3 4 (1/180 in) with DECGRA 1:1: a 1.0 in square from the 2 in mark,"))
    o(say("   with diagonals and a round circle. About 0.1 in = Pn3 read as"))
    o(say("   centipoints, not decipoints (RM 5.4.1.3 and 5.7.1 disagree)."))
    o(INDENT + picture(drawing(180, 3)) + b"\r\n")
    o(say())

    # 5. Aspect ratio.
    o(say("5. The same drawing at 90 x 90 pixels with DECGRA 2:1: 0.5 in wide,"))
    o(say("   1.0 in tall, the circle an upright ellipse."))
    o(INDENT + picture(drawing(90, 2), aspect=(2, 1)) + b"\r\n")
    o(say())

    # 6. Grey ramp.
    o(say("6. Grey ramp at 180 dpi: nine 0.5 in squares from white to solid black,"))
    o(say("   even steps, no streaks between passes of the head."))
    o(picture(grey_ramp()) + b"\r\n")
    o(say())

    # 7. Picture.
    o(say("7. A picture: the Mandelbrot set, 4.0 x 2.5 in at 180 dpi."))
    o(picture(mandelbrot()) + b"\r\n")
    o(say())

    # 8. Colour.
    if color:
        o(say("8. DECGCI colours (RGB, RM Table 5-5 offsets): black red green"))
        o(say("   blue yellow magenta cyan, each 0.5 in. All black = monochrome."))
        cols = [(0, 0, 0), (75, 0, 0), (0, 75, 0), (0, 0, 75), (50, 50, 0), (50, 0, 50), (0, 50, 50)]
        define = "".join(f"#{i + 1};2;{r};{g};{b}" for i, (r, g, b) in enumerate(cols))
        band = "".join(f"#{i + 1}!90~" for i in range(len(cols))) + "-"
        o(envelope(define + band * 15, 9, 4, (1, 1)) + b"\r\n")
        o(say())

    o(say("End of sixel test page."))
    o(b"\x0c")
    return b"".join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--colour", "--color", dest="color", action="store_true", help="add the DECGCI colour test")
    args = ap.parse_args()
    sys.stdout.buffer.write(page(args.color))


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""pbm2sixel - convert a PBM (or, with --colour, PPM) image to DEC sixels.

Writes DCS Ps1;0;Pn3 q "an;ad;W;H <sixels> ST (PPL2 RM chapter 5) to
standard output, using 7-bit controls (ESC P ... ESC \\).

The default grid suits a 180 dpi printer such as the LA75 Plus:
Pn3 = 4 decipoints (1/180 inch) and a 1:1 pixel aspect ratio, so one
PBM pixel is one dot. Ps1 9 is sent as well for printers that ignore
Pn3 (RM 5.7.2).

Make a PBM from any picture with ImageMagick, e.g. 6 inches wide:
    magick photo.jpg -resize 1080x -colorspace gray -dither FloydSteinberg \\
        -monochrome pbm:- | tools/pbm2sixel.py --init --lf > /dev/lp0

--colour reads a PPM (P3 or P6) instead and prints it with the colour
ribbon. Each pixel takes the nearest of eight colours: white (paper,
not printed), black, red, green, blue, yellow, magenta and cyan, the
8-colour palette of RM Table 5-5. Dither first for photographs, e.g.
with tests/dec-sixel-image.sh, which remaps onto exactly those colours.
"""

import argparse
import sys

ESC = b"\x1b"


def _tokenizer(data):
    """Header tokens of a PNM file. Returns (token, rest): token() gives
    the next whitespace-separated token, skipping # comments, and rest()
    the offset just after the last one read."""
    pos = 0

    def token():
        nonlocal pos
        while pos < len(data):
            c = data[pos:pos + 1]
            if c == b"#":
                while pos < len(data) and data[pos:pos + 1] not in b"\r\n":
                    pos += 1
            elif c.isspace():
                pos += 1
            else:
                break
        start = pos
        while pos < len(data) and not data[pos:pos + 1].isspace() and data[pos:pos + 1] != b"#":
            pos += 1
        return data[start:pos]

    return token, lambda: pos


def read_pbm(data):
    """Parse a PBM (P1 plain or P4 raw). Returns (width, height, rows),
    each row a bytearray of 0/1 with 1 = black."""
    token, rest = _tokenizer(data)
    magic = token()
    if magic not in (b"P1", b"P4"):
        raise ValueError("not a PBM file (need P1 or P4; convert with -monochrome pbm:-)")
    w, h = int(token()), int(token())
    rows = []
    pos = rest()
    if magic == b"P4":
        pos += 1                                  # one whitespace byte
        stride = (w + 7) // 8
        for y in range(h):
            line = data[pos + y * stride:pos + (y + 1) * stride]
            if len(line) < stride:
                raise ValueError("PBM data is short")
            rows.append(bytearray((line[x >> 3] >> (7 - (x & 7))) & 1 for x in range(w)))
    else:
        bits = [b - 0x30 for b in data[pos:] if b in (0x30, 0x31)]
        if len(bits) < w * h:
            raise ValueError("PBM data is short")
        rows = [bytearray(bits[y * w:(y + 1) * w]) for y in range(h)]
    return w, h, rows


def read_ppm(data):
    """Parse a PPM (P3 plain or P6 raw). Returns (width, height, rows),
    each row a list of (r, g, b) scaled to 0..255."""
    token, rest = _tokenizer(data)
    magic = token()
    if magic not in (b"P3", b"P6"):
        raise ValueError("not a PPM file (need P3 or P6; convert with ppm:-)")
    w, h, maxval = int(token()), int(token()), int(token())
    if not 0 < maxval < 65536:
        raise ValueError("bad PPM maxval")
    pos = rest()
    if magic == b"P6":
        pos += 1                                  # one whitespace byte
        size = 2 if maxval > 255 else 1
        raw = data[pos:pos + w * h * 3 * size]
        if len(raw) < w * h * 3 * size:
            raise ValueError("PPM data is short")
        if size == 1:
            vals = list(raw)
        else:
            vals = [raw[i] << 8 | raw[i + 1] for i in range(0, len(raw), 2)]
    else:
        vals = [int(t) for t in data[pos:].split()[:w * h * 3]]
        if len(vals) < w * h * 3:
            raise ValueError("PPM data is short")
    if maxval != 255:
        vals = [v * 255 // maxval for v in vals]
    rows = []
    for y in range(h):
        base = y * w * 3
        rows.append([tuple(vals[base + 3 * x:base + 3 * x + 3]) for x in range(w)])
    return w, h, rows


# The 8-colour palette (RM 5.8, Table 5-5): sixel colour number, the
# pure colour each pixel is matched against, and the DECGCI RGB value
# (percent) sent for it, as in tests/dec-sixeltest.py. White is paper.
# The order is the print order: light colours first, so black does not
# dirty the lighter bands of the ribbon.
PALETTE = [
    # number, name, match RGB (0..255), DECGCI RGB (0..100)
    (5, "yellow",  (255, 255, 0), (50, 50, 0)),
    (7, "cyan",    (0, 255, 255), (0, 50, 50)),
    (6, "magenta", (255, 0, 255), (50, 0, 50)),
    (3, "green",   (0, 255, 0),   (0, 75, 0)),
    (2, "red",     (255, 0, 0),   (75, 0, 0)),
    (4, "blue",    (0, 0, 255),   (0, 0, 75)),
    (1, "black",   (0, 0, 0),     (0, 0, 0)),
]
WHITE = (255, 255, 255)


def nearest(rgb):
    """Sixel colour number nearest to rgb, or 0 for white (no ink)."""
    best, best_d = 0, sum((a - b) ** 2 for a, b in zip(rgb, WHITE))
    for num, _, ref, _ in PALETTE:
        d = sum((a - b) ** 2 for a, b in zip(rgb, ref))
        if d < best_d:
            best, best_d = num, d
    return best


def colour_bands(rows, width):
    """Encode rows of (r, g, b) into sixel band strings: in each band one
    pass per colour present, each starting with DECGCI (#n) and ending
    with DECGCR ($) to go back to the left edge."""
    index = [[nearest(p) for p in row] for row in rows]
    bands = []
    for y0 in range(0, len(index), 6):
        band = index[y0:y0 + 6]
        passes = []
        for num, _, _, _ in PALETTE:
            chars = []
            for x in range(width):
                v = 0
                for k, row in enumerate(band):
                    if x < len(row) and row[x] == num:
                        v |= 1 << k
                chars.append(chr(0x3F + v))
            data = "".join(chars).rstrip("?")
            if data:
                passes.append(f"#{num}" + _rle(data))
        bands.append("$".join(passes))
    return bands


def colour_definitions():
    """DECGCI assignments (RGB, Pu 2) for every palette colour."""
    return "".join(f"#{num};2;{r};{g};{b}" for num, _, _, (r, g, b) in PALETTE)


def _rle(chars):
    """Compress runs with DECGRI (!n): worth it from 4 repeats."""
    out = []
    i = 0
    while i < len(chars):
        j = i
        while j < len(chars) and chars[j] == chars[i]:
            j += 1
        n = j - i
        out.append(f"!{n}{chars[i]}" if n >= 4 else chars[i] * n)
        i = j
    return "".join(out)


def sixel_bands(rows, width):
    """Encode rows of 0/1 into sixel band strings (no DECGNL between)."""
    bands = []
    for y0 in range(0, len(rows), 6):
        band = rows[y0:y0 + 6]
        chars = []
        for x in range(width):
            v = 0
            for k, row in enumerate(band):
                if x < len(row) and row[x]:
                    v |= 1 << k
            chars.append(chr(0x3F + v))
        bands.append(_rle("".join(chars).rstrip("?")))
    return bands


def envelope(body, ps1=9, pn3=4, aspect=(1, 1), extent=None):
    """Wrap sixel data in DCS ... q ... ST. body is a str of picture data
    (sixels and control codes) without raster attributes."""
    ra = ""
    if aspect:
        ra = f'"{aspect[0]};{aspect[1]}'
        if extent:
            ra += f";{extent[0]};{extent[1]}"
    head = f"{ps1};0;{pn3}q" if pn3 else f"{ps1}q"
    return ESC + b"P" + (head + ra + body).encode("ascii") + ESC + b"\\"


def encode(rows, width, ps1=9, pn3=4, aspect=(1, 1)):
    """A whole bitmap as one sixel string. Each band ends with DECGNL so
    the text that follows starts below the picture (RM 5.6.3); a LF
    after each is ignored in sixel mode (Table 2-2) and keeps lines short."""
    body = "".join(b + "-\n" for b in sixel_bands(rows, width))
    return envelope(body, ps1, pn3, aspect, (width, len(rows)))


def encode_colour(rows, width, ps1=9, pn3=4, aspect=(1, 1)):
    """A whole colour image as one sixel string; see encode."""
    body = colour_definitions() + "".join(b + "-\n" for b in colour_bands(rows, width))
    return envelope(body, ps1, pn3, aspect, (width, len(rows)))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("file", nargs="?", help="PBM file, or PPM with --colour (default: standard input)")
    ap.add_argument("--ps1", type=int, default=9,
                    help="Ps1 macro: grid size and aspect (RM Table 5-1), default 9")
    ap.add_argument("--grid", type=int, default=4,
                    help="Pn3 horizontal grid in decipoints (1/720 in); 0 = use Ps1. Default 4")
    ap.add_argument("--aspect", default="1:1",
                    help="pixel aspect ratio V:H for DECGRA, or 'none'. Default 1:1")
    ap.add_argument("--invert", action="store_true", help="swap black and white (PBM only)")
    ap.add_argument("--colour", "--color", dest="colour", action="store_true",
                    help="read a PPM and print in colour (colour ribbon)")
    ap.add_argument("--init", action="store_true", help="send DECSTR (ESC [ ! p) first")
    ap.add_argument("--lf", action="store_true", help="send CR LF after the picture")
    args = ap.parse_args()

    data = open(args.file, "rb").read() if args.file else sys.stdin.buffer.read()
    try:
        w, h, rows = (read_ppm if args.colour else read_pbm)(data)
    except ValueError as e:
        sys.exit(f"pbm2sixel: {e}")
    if args.invert and not args.colour:
        rows = [bytearray(1 - b for b in r) for r in rows]
    aspect = None if args.aspect == "none" else tuple(int(n) for n in args.aspect.split(":"))

    out = sys.stdout.buffer
    if args.init:
        out.write(ESC + b"[!p")
    enc = encode_colour if args.colour else encode
    out.write(enc(rows, w, args.ps1, args.grid, aspect))
    if args.lf:
        out.write(b"\r\n")


if __name__ == "__main__":
    main()

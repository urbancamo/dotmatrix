#!/usr/bin/env python3
"""pbm2sixel - convert a PBM bitmap to a DEC sixel graphics string.

Writes DCS Ps1;0;Pn3 q "an;ad;W;H <sixels> ST (PPL2 RM chapter 5) to
standard output, using 7-bit controls (ESC P ... ESC \\).

The default grid suits a 180 dpi printer such as the LA75 Plus:
Pn3 = 4 decipoints (1/180 inch) and a 1:1 pixel aspect ratio, so one
PBM pixel is one dot. Ps1 9 is sent as well for printers that ignore
Pn3 (RM 5.7.2).

Make a PBM from any picture with ImageMagick, e.g. 6 inches wide:
    magick photo.jpg -resize 1080x -colorspace gray -dither FloydSteinberg \\
        -monochrome pbm:- | tools/pbm2sixel.py --init --lf > /dev/lp0
"""

import argparse
import sys

ESC = b"\x1b"


def read_pbm(data):
    """Parse a PBM (P1 plain or P4 raw). Returns (width, height, rows),
    each row a bytearray of 0/1 with 1 = black."""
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

    magic = token()
    if magic not in (b"P1", b"P4"):
        raise ValueError("not a PBM file (need P1 or P4; convert with -monochrome pbm:-)")
    w, h = int(token()), int(token())
    rows = []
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


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("file", nargs="?", help="PBM file (default: standard input)")
    ap.add_argument("--ps1", type=int, default=9,
                    help="Ps1 macro: grid size and aspect (RM Table 5-1), default 9")
    ap.add_argument("--grid", type=int, default=4,
                    help="Pn3 horizontal grid in decipoints (1/720 in); 0 = use Ps1. Default 4")
    ap.add_argument("--aspect", default="1:1",
                    help="pixel aspect ratio V:H for DECGRA, or 'none'. Default 1:1")
    ap.add_argument("--invert", action="store_true", help="swap black and white")
    ap.add_argument("--init", action="store_true", help="send DECSTR (ESC [ ! p) first")
    ap.add_argument("--lf", action="store_true", help="send CR LF after the picture")
    args = ap.parse_args()

    data = open(args.file, "rb").read() if args.file else sys.stdin.buffer.read()
    try:
        w, h, rows = read_pbm(data)
    except ValueError as e:
        sys.exit(f"pbm2sixel: {e}")
    if args.invert:
        rows = [bytearray(1 - b for b in r) for r in rows]
    aspect = None if args.aspect == "none" else tuple(int(n) for n in args.aspect.split(":"))

    out = sys.stdout.buffer
    if args.init:
        out.write(ESC + b"[!p")
    out.write(encode(rows, w, args.ps1, args.grid, aspect))
    if args.lf:
        out.write(b"\r\n")


if __name__ == "__main__":
    main()

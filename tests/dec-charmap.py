#!/usr/bin/env python3
"""Print a chart of how decppmd converts Unicode to the DEC LA75 Plus.

Usage:
    python3 tests/dec-charmap.py > /dev/lp0
    python3 tests/dec-charmap.py | lp -d la75 -o raw
    python3 tests/dec-charmap.py --text | less        # on-screen companion
    python3 tests/dec-charmap.py --charset ASCII > /dev/lp0

Nothing here copies the renderer's tables: every character is run
through decppmd and the bytes that come back are printed as they are.
So the page shows what a document would really get, including iconv's
fallbacks, which differ between systems (macOS, glibc).

Part 1 charts the DEC character sets by code position, with the Unicode
character decppmd sends there. Part 2 goes through Unicode block by
block: the printed result, the route taken and the character's name.
Compare the printed glyph with the name, or with the --text listing,
which shows the same entries with the real Unicode characters.

The page is set at 16.5 cpi (132 columns), 6 lpi. DECPPMD overrides the
binary (default: bin/decppmd next to this script).
"""

import argparse
import codecs
import os
import re
import subprocess
import sys
import unicodedata

HERE = os.path.dirname(os.path.abspath(__file__))
DECPPMD = os.environ.get("DECPPMD", os.path.join(HERE, "..", "bin", "decppmd"))
SOURCE = os.path.join(HERE, "..", "src", "md_dec.c")

ESC = b"\x1b"
WIDTH = 132                  # columns at 16.5 cpi
PAGE_LINES = 60              # lines per sheet, heading included
MARK = b"@@"


def span(first, last):
    return list(range(first, last + 1))


def chars(text):
    return [ord(c) for c in text]


# Part 2: (title, code points). Unassigned code points are skipped.
BLOCKS = [
    ("Latin-1 Supplement", span(0x00A0, 0x00FF)),
    ("Latin Extended-A", span(0x0100, 0x017F)),
    ("Latin Extended-B and spacing modifiers",
     [0x0192, 0x0218, 0x0219, 0x021A, 0x021B, 0x02C6, 0x02C7, 0x02D8,
      0x02D9, 0x02DA, 0x02DB, 0x02DC, 0x02DD]),
    ("Greek", span(0x0391, 0x03C9) + [0x03D1, 0x03D5, 0x03D6]),
    ("General Punctuation", span(0x2010, 0x2027) + span(0x2030, 0x203E) + [0x2044]),
    ("Superscripts and subscripts", span(0x2070, 0x209C)),
    ("Currency", span(0x20A0, 0x20C0)),
    ("Letterlike symbols and fractions",
     chars("℃℅ℓ№℗™Ω℧Å℮ℵ") + span(0x2150, 0x215F) + span(0x2160, 0x216B)),
    ("Arrows", span(0x2190, 0x2199) + chars("↔↕↦↩↪⇐⇑⇒⇓⇔⇕")),
    ("Mathematical operators",
     chars("∀∂∃∅∆∇∈∉∋∏∐∑−∓∕∗∘∙√∛∝∞∟∠∣∥∧∨∩∪∫∬∮∴∵∶∷∼∽≃≅≈≌≒≠≡≢≤≥≦≧≪≫"
           "≮≯⊂⊃⊄⊅⊆⊇⊕⊖⊗⊘⊙⊢⊣⊤⊥⊿⋀⋁⋂⋃⋄⋅⋆⋮⋯⋰⋱")),
    ("Miscellaneous technical",
     chars("⌀⌂⌈⌉⌊⌋⌐⌘⌠⌡") + span(0x239B, 0x23AD) + chars("⎷⎺⎻⎼⎽⏎")),
    ("Control pictures", span(0x2400, 0x2426)),
    ("Box drawing", span(0x2500, 0x257F)),
    ("Block elements", span(0x2580, 0x259F)),
    ("Geometric shapes", chars("■□▢▪▫▬▭▮▯▲△▴▵▶▷▸▹►▻▼▽▾▿◀◁◂◃◄◅◆◇◈◉◊○◌◎●◐◑◘◙◢◣◤◥◦◯")),
    ("Symbols, dingbats and emoji",
     chars("★☆☐☑☒☓☺☻☼♀♂♠♡♢♣♤♥♦♧♩♪♫♬♭♮♯⚠⚡✓✔✕✖✗✘✚✦❖❤➔➜➤⟵⟶⟷")
     + chars("😀😉👍👎🔥🚀✅❌")),
]


def decodes_to(byte, charset, cp):
    """True if byte is cp itself in charset, not a fallback for it."""
    try:
        return byte.decode(charset) == chr(cp)
    except (UnicodeDecodeError, LookupError):
        return False


class Entry:
    """One Unicode character and what decppmd sends for it."""

    def __init__(self, cp, out, charset, plain):
        self.cp = cp
        self.out = out                       # bytes for the printer
        self.set = None                      # "GR", "SS2" or "SS3"
        self.pos = None                      # code position in that set
        if len(out) == 3 and out[:2] in (ESC + b"N", ESC + b"O"):
            self.set = "SS2" if out[1:2] == b"N" else "SS3"
            self.pos = out[2]
            self.route, self.cols = f"{self.set} {self.pos:02X}", 1
        elif len(out) == 1 and out[0] >= 0xA0 and decodes_to(out, charset, cp):
            self.set, self.pos = "GR", out[0]
            self.route, self.cols = f"GR  {self.pos:02X}", 1
        elif cp in plain and len(out) == 1:
            self.route, self.cols = f"ASCII {out[0]:02X}", 1
        elif not out:
            self.route, self.cols = "dropped", 0
        elif out == b"?":
            self.route, self.cols = "no glyph", 1
        else:
            self.route, self.cols = "iconv", len(out)

    @property
    def name(self):
        return unicodedata.name(chr(self.cp), "?").lower()


def run(args, data=b""):
    try:
        p = subprocess.run([DECPPMD] + args, input=data, capture_output=True)
    except OSError as e:
        sys.exit(f"dec-charmap: cannot run {DECPPMD} ({e.strerror}); build with `make`")
    if p.returncode:
        sys.exit("dec-charmap: " + p.stderr.decode(errors="replace").strip())
    return p.stdout


def probe(cp, charset, plain):
    """The bytes decppmd prints for code point cp. A code block keeps
    spaces of every kind; the markers cut the character out."""
    doc = f"```\n@@{chr(cp)}@@\n```\n".encode()
    out = run(["--no-init", "--no-ff", "--charset", charset], doc)
    first, last = out.find(MARK), out.rfind(MARK)
    if first < 0 or last <= first:
        sys.exit(f"dec-charmap: unexpected output for U+{cp:04X}: {out!r}")
    return Entry(cp, out[first + 2:last], charset, plain)


def renderer_table(name):
    """Code points listed in one of md_dec.c's tables, so that part 2
    cannot silently miss a mapping added there."""
    with open(SOURCE, encoding="utf-8") as f:
        m = re.search(name + r"\[\] = \{(.*?)\n\};", f.read(), re.S)
    if not m:
        sys.exit(f"dec-charmap: table {name} not found in {SOURCE}")
    return [int(h, 16) for h in re.findall(r"\{ 0x([0-9A-F]{4}),", m.group(1))]


def collect(charset):
    seen, blocks = set(), []
    subs = set(renderer_table("PLAIN"))
    for title, cps in BLOCKS:
        cps = [c for c in cps if unicodedata.category(chr(c)) != "Cn"]
        blocks.append((title, [probe(c, charset, subs) for c in cps]))
        seen.update(cps)
    rest = sorted(set(renderer_table("SPECIAL") + renderer_table("TECHNICAL")) | subs)
    rest = [c for c in rest if c not in seen]
    if rest:
        blocks.append(("Others in the renderer's tables",
                       [probe(c, charset, subs) for c in rest]))
    return blocks


def charts(blocks, charset):
    """Part 1: (title, set, columns of code positions, prefix bytes,
    {position: [code points]})."""
    used = {"GR": {}, "SS2": {}, "SS3": {}}
    for _, entries in blocks:
        for e in entries:
            if e.set:
                used[e.set].setdefault(e.pos, []).append(e.cp)
    # Every position of the --charset set, whether or not part 2 reached it.
    if codecs.lookup(charset).name != "ascii":
        for pos in range(0xA0, 0x100):
            try:
                cp = ord(bytes([pos]).decode(charset))
            except (UnicodeDecodeError, LookupError):
                continue
            cps = used["GR"].setdefault(pos, [])
            if cp not in cps:
                cps.insert(0, cp)
    out = []
    if used["GR"]:
        out.append((f"G1 in GR: {charset} supplemental set", "GR",
                    span(0xA, 0xF), b"", used["GR"]))
    out.append(("G2 by SS2 (ESC N): DEC Special Graphics, 5F-7E", "SS2",
                [5, 6, 7], ESC + b"N", used["SS2"]))
    out.append(("G3 by SS3 (ESC O): DEC Technical, 21-7E", "SS3",
                span(2, 7), ESC + b"O", used["SS3"]))
    return out


def positions(setname, col):
    for row in range(16):
        pos = col << 4 | row
        if setname == "SS2" and not 0x5F <= pos <= 0x7E:
            pos = None
        if setname == "SS3" and not 0x21 <= pos <= 0x7E:
            pos = None
        yield pos


# ----- layout: a line is (printer bytes, UTF-8 text for --text) -----

def plain(text):
    return text.encode("ascii", "replace"), text


def chart_lines(setname, cols, prefix, used):
    """A code chart, 16 rows deep, one column per high nibble. Each cell
    is: position, the DEC glyph, the first code point sent there, and +n
    for further ones."""
    cell = 21
    grid = [list(positions(setname, c)) for c in cols]
    for row in range(16):
        b, t = bytearray(), []
        for column in grid:
            pos = column[row]
            if pos is None:
                b += b" " * cell
                t.append(" " * cell)
                continue
            cps = used.get(pos, [])
            ref = f"U+{cps[0]:04X}" if cps else "-"
            if len(cps) > 1:
                ref += f" +{len(cps) - 1}"
            glyph = bytes([pos]) if not prefix else prefix + bytes([pos])
            shown = printable(cps[0]) if cps else " "
            b += f"{pos:02X}  ".encode() + glyph + f"  {ref:<{cell - 7}}".encode()
            t.append(f"{pos:02X}  {shown}  {ref:<{cell - 7}}")
        if bytes(b).strip():
            yield bytes(b).rstrip(), "".join(t).rstrip()


def printable(cp):
    """The character itself for --text, or a blank if it would not show."""
    c = chr(cp)
    return " " if unicodedata.category(c)[0] in "CZ" or unicodedata.combining(c) else c


def entry_cell(e, width):
    """U+XXXX, printed result, route, name, padded to width columns."""
    head = f"U+{e.cp:04X}".ljust(9)
    pad = " " * max(6 - e.cols, 1)
    used = 9 + e.cols + len(pad) + 9
    tail = f"{e.route:<8} {e.name}"[:9 + max(width - used - 2, 0)]
    tail = tail.ljust(width - 9 - e.cols - len(pad))
    # --text has the real character, then any fallback text printed for it.
    shown = printable(e.cp) + "  "
    if e.route == "iconv" or e.route.startswith("ASCII"):
        shown += e.out.decode("latin-1")
    return (head.encode() + e.out + (pad + tail).encode("ascii", "replace"),
            head + shown.ljust(9)[:9] + tail[:-3])


def entry_lines(entries):
    """Two columns, read down the left one and then the right."""
    half = (len(entries) + 1) // 2
    for i in range(half):
        b, t = entry_cell(entries[i], WIDTH // 2)
        if i + half < len(entries):
            b2, t2 = entry_cell(entries[i + half], WIDTH // 2)
            b, t = b + b2, t + t2
        yield b.rstrip(b" "), t.rstrip()


def summary(blocks):
    names = ["GR", "SS2", "SS3", "ASCII", "iconv", "no glyph", "dropped"]
    count = dict.fromkeys(names, 0)
    for _, entries in blocks:
        for e in entries:
            count[e.set or ("ASCII" if e.route.startswith("ASCII") else e.route)] += 1
    total = sum(count.values())
    return (f"{total} characters: " +
            ", ".join(f"{count[n]} {n}" for n in names if count[n]))


def sample_lines(charset):
    """Characters in use, rendered by decppmd: box drawing must join."""
    doc = ("```\n"
           "┌──────────┬──────────┐   Greek:  Η γρήγορη αλεπού; α β γ δ ε θ λ μ π σ φ ω Ω\n"
           "│ ┏━━━━━━┓ │ ╔══════╗ │   Maths:  ∀ε>0  ∑ x² ≤ π·r² ≠ √∞ ± ∫ ∂ƒ ⇒ A ⊂ B ∪ C\n"
           "├──────────┼──────────┤   Arrows: ← ↑ → ↓ ⇐ ⇒ ⇔ ↔    Marks: ◆ ▒ ° £ · × ÷\n"
           "│ ╭──────╮ │ light,   │   Text:   “quotes” ‘single’ – — … • € ™ © ® ½ ¾ é ñ ß\n"
           "└──────────┴──────────┘\n"
           "```\n")
    # --cpi 16 keeps decppmd's code blocks at the chart's width.
    out = run(["--no-init", "--no-ff", "--cpi", "16", "--charset", charset],
              doc.encode())
    printed = out.split(b"\r\n")
    source = doc.split("\n")[1:-2]
    body = [l for l in printed if l.strip()]
    for i, line in enumerate(body):
        yield line, source[i] if i < len(source) else ""


def sections(blocks, charset):
    """(heading, lines) pairs in print order."""
    intro = [
        plain("Route: GR xx = in the --charset set; SS2 xx = DEC Special Graphics; SS3 xx = DEC Technical;"),
        plain("ASCII xx = decppmd's own substitute; iconv = the system's fallback text; no glyph = prints as ?."),
        plain("Chart cells: position, DEC glyph, the Unicode character sent there (+n more map to it too);"),
        plain("a dash means decppmd sends nothing to that position."),
        plain(summary(blocks)),
    ]
    yield "How to read this chart", intro
    yield "Characters in use (box lines should join across and down)", list(sample_lines(charset))
    for title, setname, cols, prefix, used in charts(blocks, charset):
        yield "Part 1. " + title, list(chart_lines(setname, cols, prefix, used))
    for title, entries in blocks:
        yield "Part 2. " + title, list(entry_lines(entries))


def paginate(secs):
    """Pages of ("head"|"line", payload). A section starts a new page if
    fewer than six lines of it would fit, and repeats its heading when it
    runs over."""
    page, pages = [], []
    room = PAGE_LINES - 2                       # page title and blank

    def new_page():
        nonlocal page
        if page:
            pages.append(page)
        page = []

    for title, lines in secs:
        need = 1 + min(len(lines), 6)
        if page and len(page) + 1 + need > room:
            new_page()
        if page:
            page.append(("line", (b"", "")))
        page.append(("head", title))
        for line in lines:
            if len(page) >= room:
                new_page()
                page.append(("head", title + " (continued)"))
            page.append(("line", line))
    new_page()
    return pages


def title_of(n, total, charset):
    return f"UNICODE TO DEC LA75 PLUS (decppmd, --charset {charset})   page {n} of {total}"


def printer_page(pages, charset):
    # The prologue is decppmd's own, so the G sets match what it uses.
    out = bytearray(run(["--cpi", "16", "--no-ff", "--charset", charset]))
    bold, off = ESC + b"[1m", ESC + b"[22m"
    for n, page in enumerate(pages, 1):
        out += bold + title_of(n, len(pages), charset).encode() + off + b"\r\n\r\n"
        for kind, item in page:
            if kind == "head":
                out += ESC + b"[4m" + item.encode("ascii", "replace") + ESC + b"[24m\r\n"
            else:
                out += item[0] + b"\r\n"
        out += b"\x0c"
    return bytes(out)


def text_page(pages, charset):
    out = []
    for n, page in enumerate(pages, 1):
        out += [title_of(n, len(pages), charset), ""]
        for kind, item in page:
            out.append(item if kind == "head" else item[1])
        out.append("")
    return "\n".join(out) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--charset", default="ISO-8859-1",
                    help="as for decppmd --charset (default ISO-8859-1)")
    ap.add_argument("--text", action="store_true",
                    help="write a UTF-8 listing of the chart instead of printer bytes")
    args = ap.parse_args()

    run(["--no-init", "--no-ff", "--charset", args.charset])    # reject early
    blocks = collect(args.charset)
    pages = paginate(sections(blocks, args.charset))
    if args.text:
        sys.stdout.buffer.write(text_page(pages, args.charset).encode())
    else:
        sys.stdout.buffer.write(printer_page(pages, args.charset))


if __name__ == "__main__":
    main()

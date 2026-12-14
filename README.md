# dotmatrix — dot-matrix printer control utilities

`dotmatrix` is a family of small Unix-style filters that drive
dot-matrix printers from a shell pipeline.  It supports three printer
command languages: Epson **ESC/P**, **IBM Proprinter X24E** and
**DEC PPL2**.

The Epson tool, `escp`, emits **ESC/P** and **ESC/P 2** control sequences
for Epson-compatible printers.  It is designed for the **PSI PP-404** but
works with any printer that understands the standard Epson command set
(LQ-series 24-pin printers, many label printers, RPI receipt printers,
etc.).

Alongside it the repository ships [`escpmd`](#escpmd--markdown-filter), a
sibling filter that renders **Markdown** documents through the same
code generator, an [IBM Proprinter X24E](#ibm-proprinter-x24e--ibmpp-and-ibmppmd)
pair, `ibmpp` and `ibmppmd`, and a [DEC PPL2](#dec-ppl2--decpp-and-decppmd)
pair, `decpp` and `decppmd`, for printers such as the DEC LA75 Plus.

The tool follows the classic Unix "do one thing well" philosophy: it
writes bytes to stdout (or to a file) and is intended to live in a
pipeline that turns plain text into a print-ready stream.

```sh
# Initialise the printer, switch to 12 cpi, bold, print a file,
# eject the page and send everything to /dev/lp0.
{
    escp --init --cpi 12 --bold on
    cat report.txt
    escp --bold off --ff
} > /dev/lp0
```

## Build and install

The only third-party code is [md4c](https://github.com/mity/md4c),
vendored under `src/vendor/md4c/` for the Markdown filters.  Otherwise a C99
compiler and `make` are enough.

```sh
git clone https://github.com/urbancamo/dotmatrix.git
cd dotmatrix
make                       # builds bin/escp, escpmd, ibmpp, ibmppmd, decpp and decppmd
make test                  # runs the six byte-level test suites
sudo make install          # installs the binaries + man pages
```

`PREFIX`, `DESTDIR`, `CC`, `CFLAGS`, `LDFLAGS` can all be overridden
on the make command line in the usual way.

Tested on macOS (clang), Linux (gcc/clang) and the BSDs.

## Quick reference

Run `escp --help` for the full option list, or read the man page
installed at `${PREFIX}/share/man/man1/escp.1`.

| Need                          | Option                           |
|-------------------------------|----------------------------------|
| Reset printer                 | `--init` / `-i` / `--reset`      |
| 10/12/15 cpi                  | `--pica`, `--elite`, `--cpi 15`  |
| Bold on/off                   | `--bold on` / `--bold off`       |
| Underline / italic            | `--underline on` / `--italic on` |
| Switch to NLQ draft           | `--quality draft`                |
| Pick a font                   | `--font courier`                 |
| Form-feed                     | `--ff`                           |
| Send arbitrary bytes          | `--raw 1B40` or `--raw "1B 40"`  |
| Inline literal text           | `--text "Hello"`                 |

Options are emitted in command-line order, so the byte stream reflects
exactly what you typed.

## Supported commands

See [docs/commands.md](docs/commands.md) for the full table of every
ESC/P command implemented, each mapped to its CLI option and verified
against Appendix F of the PSI PP-404 Operator's Manual.

## Examples

Plain-text printing with a bold header:

```sh
{
    escp --init --cpi 10
    escp --bold on --text "INVOICE 0042" --bold off --lf --lf
    cat invoice.txt
    escp --ff
} | lp -d pp404
```

Switch to compressed printing and 8 lpi for a long log dump:

```sh
{ escp --init --cpi 15 --lpi 8 ; cat /var/log/messages ; escp --ff; } > /dev/usb/lp0
```

Send a hand-coded escape sequence (here, the page-eject for the
PP-404's automatic sheet feeder):

```sh
escp --raw "1B 5B 3C 73"
```

## escpmd — Markdown filter

`escpmd` is a companion tool that turns a Markdown document into the
same kind of ESC/P byte stream `escp` emits.  It reads from stdin or
from one or more files and writes to stdout (or to `-o FILE`):

```sh
escpmd README.md | lp -d pp404
cat doc.md | escpmd --cpi 12 --quality lq > pp404.bin
```

By default `escpmd` emits an `ESC @` prologue, sets the body style
(`--cpi`, `--font`, `--quality`, `--lpi`, optional margins) and ends
the document with a form-feed.  Pass `--no-init` and/or `--no-ff` when
you want to slot it into a pipeline that already manages the printer:

```sh
{
    escp --init --left-margin 6 --cpi 12
    escpmd --no-init --no-ff doc.md
    escp --ff
} > /dev/usb/lp0
```

Markdown is parsed with [md4c](https://github.com/mity/md4c), vendored
under `src/vendor/md4c/`.  The full Markdown→ESC/P translation table is
in [docs/escpmd-mapping.md](docs/escpmd-mapping.md); run `man escpmd`
for the option reference.

## IBM Proprinter X24E — ibmpp and ibmppmd

`ibmpp` and `ibmppmd` are the IBM Proprinter X24E counterparts of `escp`
and `escpmd`, written for the 80-column **DEC LA75 Plus** on its parallel
port. They take the same options wherever the meaning is the same.

```sh
# A plain-text file: --crlf turns Unix LF line endings into CR LF.
ibmpp --init --print-mode lq,10 --crlf --ff < notes.txt > /dev/lp0

# A Markdown document, word-wrapped to the 80-column carriage.
ibmppmd README.md | lp -d la75
```

The X24E differs from ESC/P in ways that matter:

- Lines must end in CR LF. `ibmppmd` always emits CR LF and turns the
  printer's own auto line feed off; for plain text use `ibmpp --crlf`.
- There is no italic, double-strike or font selection. `ibmppmd`
  underlines italic text.
- Pitches are 10, 12 and 17 cpi (no 15). `ibmppmd` steps wide tables
  down through 12 and 17 cpi to fit 80 columns.
- The default character set is CP437. `ibmppmd --charset CP850` also
  switches the printer to code page 850.
- Some bytes mean different things (`ESC P`, `ESC 5`, `ESC G`/`ESC H`,
  `DC2`), so never mix `escp` and `ibmpp` output in one stream.

[docs/ibm-commands.md](docs/ibm-commands.md) lists every command with
its CLI option and the table in Appendix D of the
[LA75 Plus manual](reference/la75plus/LA75EUG1.pdf) it comes
from ([Markdown version](reference/la75plus/manual/appendix-d-ibm-proprinter-x24e-quick-reference.md)). `tests/ibm-testpage.sh` prints a page that exercises all of them,
for checking a real printer. Run `man ibmpp` / `man ibmppmd` for the
option reference.

## DEC PPL2 — decpp and decppmd

`decpp` and `decppmd` drive the same **DEC LA75 Plus** in its native DEC
mode (DEC PPL2, the ANSI printing protocol), which does more than the
X24E emulation: real italic, strike-through, double underline, seven
pitches from 10 to 18 cpi, and box drawing, arrows, maths and Greek from
the DEC character sets.

```sh
# A plain-text file in Latin-1 at 12 cpi.
decpp --init --charset ISO-8859-1 --cpi 12 --crlf --ff < notes.txt > /dev/lp0

# A Markdown document.
decppmd README.md | lp -d la75

# With the colour ribbon: cyan links, coloured headings, a colour picture.
decppmd --colour README.md | lp -d la75
COLOUR=1 sh tests/dec-sixel-image.sh photo.jpg > /dev/lp0
```

- `decpp --init` (and the `decppmd` prologue) sends DECSTR, which also
  switches the printer out of X24E emulation, so DEC mode works on the
  parallel port too. DECSTR ejects the page first if the paper is not at
  top of form.
- **Neither tool switches back.** After a DEC job, use
  `decpp --protocol ibm`, the front-panel Protocol switch or a power
  cycle before sending `ibmpp`/`ibmppmd` output, or it prints as junk.
- Text is ISO 8859 (default ISO-8859-1). `decppmd` prints characters the
  set lacks, such as `┌─┐ → ≤ π α`, from DEC Special Graphics or DEC
  Technical, and still wraps them as one column each.
- Headings use double-width pitch (there is no double height), links are
  double-underlined (single inside bold text), and wide tables step through 12, 13.2, 15, 16.5,
  17.1 and 18 cpi.
- With the colour ribbon, `decppmd --colour` prints links in cyan and
  H1/H2/H3 headings in red/green/magenta, and `decpp --colour NAME`
  selects a text colour. The manuals don't document text colour in DEC
  mode; these use ANSI SGR 30-36, which work on the LA75 Plus.
  See [docs/la75-colour.md](docs/la75-colour.md).

[docs/dec-commands.md](docs/dec-commands.md) lists every command with
its CLI option, its table in Appendix C of the
[LA75 Plus manual](reference/la75plus/manual/appendix-c-dec-ppl2-quick-reference.md)
and its entry in the
[PPL2 Programming Reference Manual](reference/la75plus/ppl2-manual/README.md).
`tests/dec-testpage.sh` prints a page for checking a real printer,
`tests/dec-charmap.py` a chart of how Unicode characters convert, and
`tests/dec-sixeltest.py` a sixel graphics page. `tests/dec-sixel-image.sh`
prints a test card, or any image given as an argument, in sixels
(`tools/pbm2sixel.py` converts a PBM bitmap); with `COLOUR=1` the image
is printed in colour (DECGCI, 8-colour palette). Run
`man decpp` / `man decppmd` for the option reference.

## LA75 Plus colour ribbon

If everything prints black with the colour ribbon fitted, check the
microswitch on the bottom edge of the cartridge holder. The cartridge has
to press it in for the printer to use colour. This applies in both IBM
and DEC modes.

## License

See [LICENSE](LICENSE).

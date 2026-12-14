# LA75 Plus colour (DEC PPL2) — Implementation Plan

Status: **Implemented 2026-11-30.** Text colour bytes still need checking on
the hardware (see "Hardware check").

With the colour ribbon (LA75R-KC) installed, the LA75 Plus prints in four
ribbon colours: black, yellow, magenta and cyan. Overprinting them gives
red, green and blue (LA75 Plus manual, preface). This change adds colour
to the DEC PPL2 tools:

1. **Colour images.** `tools/pbm2sixel.py --colour` reads a PPM and emits
   colour sixels. `tests/dec-sixel-image.sh` gets `COLOUR=1`.
2. **`decppmd --colour`.** Links print in blue, and headings get a colour
   per level so that H1 and H2 no longer look the same, and neither do H4–H6.
3. **`decpp --colour NAME`.** The low-level emitter exposes the command,
   as it does every other command.

## What the manuals say

| Feature | Command | Source | Status |
|---------|---------|--------|--------|
| Sixel colour | `DECGCI` `#Pc;Pu;Px;Py;Pz` | PPL2 RM 5, Tables 5-4/5-5 | Documented. On an 8-colour device the RGB value is matched to the nearest of black, red, green, blue, yellow, magenta, cyan and white |
| Text colour, DEC mode | none | LA75 Plus App. C, PPL2 RM 7 | **Not documented.** ANSI SGR 30–37 is the usual choice (other DEC colour printers use it), and `COLOR=1 tests/dec-testpage.sh` already probes it |
| Text colour, IBM X24E mode | `ESC r n` | LA75 Plus App. D, Table D-5 | Documented, but only in X24E mode, so `decppmd` can't use it |

## Design

### Text colour (`dec_codes`, `decpp`)

- `dec_colour(out, c)` sends SGR `30 + c` with the ANSI numbering: 0 black,
  1 red, 2 green, 3 yellow, 4 blue, 5 magenta, 6 cyan. Black is sent
  as SGR 30 rather than SGR 39 ("default colour"), in case the printer
  supports only 30–37. This is the only place the text-colour bytes are
  chosen, so if the hardware check fails, only this function changes.
- `dec_colour_from_name()` accepts black|red|green|yellow|blue|magenta|cyan.
- `decpp --colour NAME` (alias `--color`).

### Markdown (`md_printer.h`, `md_main.c`, `md_dec.c`)

- New optional hook `void (*colour)(FILE *out, int c)`, using the same
  0–6 numbering (`MD_COLOUR_*`). NULL means `--colour` is rejected with
  "this printer has no colour support", the same way `--font` is rejected.
- `--colour` (alias `--color`) turns it on. Without the flag the output
  is byte-identical to today's, so existing fixtures stay valid.
- The renderer keeps a colour stack: push on entering a heading or link,
  and pop to restore. A link inside a heading prints blue, and the
  heading colour comes back after it. Colour changes go through the
  staging stream like other SGRs, so they take no columns when wrapping.
- Mapping. Yellow and cyan are too pale on paper for text, and blue is
  kept for links.

  | Element | Colour |
  |---------|--------|
  | H1 | red |
  | H2 | green |
  | H3 | magenta |
  | H4–H6 | black (unchanged) |
  | link text | blue |

  Changed after testing on the printer: blue looks too much like black,
  so link text is now cyan.

  Links inside table cells stay black, because table cells take no link styling now either.

### Images (`tools/pbm2sixel.py`, `tests/dec-sixel-image.sh`)

- `--colour` reads PPM (P3/P6) and maps each pixel to the nearest of
  the 8 colours. White is paper and is not printed. It does no dithering
  itself: `dec-sixel-image.sh` has ImageMagick dither with
  `-remap` onto the 8-colour palette, the same way the monochrome path
  uses `pattern:gray50`.
- The palette is defined with `DECGCI` RGB values from RM Table 5-5,
  the same values `tests/dec-sixeltest.py --color` uses.
- Each 6-row band prints one pass per colour that appears in it. Passes
  are separated by `$` (DECGCR), and the band ends with `-`. Passes run
  light to dark (yellow, cyan, magenta, green, red, blue, black), so
  black isn't smeared into the lighter ribbon bands.
- The monochrome path is unchanged.

## Tests

- `tests/dec-cases.txt`: `decpp --colour` for each name, plus a rejected name.
- `tests/decmd-cases/`: headings H1–H6 and a link (including one inside a
  heading) with `--colour`; a case that `--colour` on `escpmd` and
  `ibmppmd` is rejected (in `run-md.sh`'s error checks).
- `tests/sixel-cases/` plus `tests/run-sixel.sh`: tiny PBM and PPM inputs
  with their expected sixel output, run by `make test` (skipped with a
  note if `python3` is missing).

## Hardware check

On the LA75 Plus with the colour ribbon:

1. `COLOR=1 sh tests/dec-testpage.sh > /dev/lp0`: does SGR 31–36 print
   in colour, and do SGR 30 and SGR 39 both return to black?
2. `python3 tests/dec-sixeltest.py --color > /dev/lp0`: seven colour squares.
3. `COLOUR=1 sh tests/dec-sixel-image.sh photo.jpg > /dev/lp0`.
4. `decppmd --colour docs/escpmd-features.md > /dev/lp0`.

Record the results in `docs/dec-commands.md` section 10. If step 1 fails,
text colour on the DEC side needs another approach. The image path
doesn't depend on it.

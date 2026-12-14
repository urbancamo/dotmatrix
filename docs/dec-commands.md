# Supported DEC PPL2 Commands

This table lists the DEC PPL2 commands implemented by `decpp` (and used
by `decppmd`). Each command is one that Appendix C ("DEC PPL2 Quick
Reference") of the
[DEC LA75 Plus manual](../reference/la75plus/LA75EUG1.pdf)
([Markdown version](../reference/la75plus/manual/appendix-c-dec-ppl2-quick-reference.md))
lists for the LA75 Plus; the table number is given for each group. Its
behaviour comes from the
[DEC PPL2 Programming Reference Manual](../reference/la75plus/PPLV2PMB.PDF)
("RM"; [Markdown version](../reference/la75plus/ppl2-manual/README.md)),
and each mnemonic links to its Command Dictionary entry.

Unlike ESC/P and the X24E, numeric parameters are **ASCII decimal
digits** separated by `;`, so `CSI 6;75 s` is the bytes
`1B 5B 36 3B 37 35 73`. `CSI` is always sent in its 7-bit form,
`ESC [` (`1B 5B`), and the other C1 controls likewise as `ESC` + a
letter, so output never depends on how the printer handles 8-bit C1.

> **Not Epson, not X24E.** `SI` and `SO` are character-set shifts here,
> not condensed or double width. Never mix `decpp` output with `escp`
> or `ibmpp` output in one stream.

## 1. Control characters

| Hex | Mnemonic | Function                     | CLI option |
|-----|----------|------------------------------|------------|
| 07  | BEL      | Bell                         | `--bell`   |
| 08  | BS       | Backspace                    | `--bs`     |
| 09  | HT       | Horizontal tab               | `--ht`     |
| 0A  | LF       | Line feed (see LNM)          | `--lf`     |
| 0B  | VT       | Vertical tab                 | `--vt`     |
| 0C  | FF       | Form feed                    | `--ff`     |
| 0D  | CR       | Carriage return (see DECCRNLM) | `--cr`   |

## 2. Reset and protocol (Table C-10)

| Bytes         | Mnemonic                       | Function                                   | CLI option        |
|---------------|--------------------------------|--------------------------------------------|-------------------|
| `CSI ! p`     | [DECSTR][cm-decstr] (RM 7-54)  | Soft reset; also leaves X24E emulation. Conditional form feed (RM 3-11) | `--init`, `--reset`, `-i` |
| `ESC c`       | [RIS][cm-ris] (RM 7-71)        | Reset to initial state                     | `--ris`           |
| `ESC % @`     | [ROCS][cm-rocs] (RM 7-72)      | Return to DEC PPL2                         | `--protocol dec`  |
| `ESC % =`     | [SOCS][cm-socs] (RM 7-82)      | Switch to IBM Proprinter X24E emulation    | `--protocol ibm`  |

[cm-decstr]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-decstr
[cm-ris]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-ris
[cm-rocs]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-rocs
[cm-socs]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-socs

## 3. Pitch, quality and line spacing (Tables C-4, C-10)

| Bytes          | Mnemonic                        | Function                     | CLI option |
|----------------|---------------------------------|------------------------------|------------|
| `CSI Ps w`     | [DECSHORP][cm-decshorp] (RM 7-45) | Horizontal pitch           | `--cpi N`, `--expanded N`, `--pitch PS` |
| `CSI Ps " z`   | [DECDEN][cm-decden] (RM 7-25)   | 1 draft, 2 letter quality, 3 near letter quality | `--quality draft\|lq\|nlq` |
| `CSI Ps z`     | [DECVERP][cm-decverp] (RM 7-58) | Vertical pitch               | `--lpi N`  |

[cm-decshorp]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-decshorp
[cm-decden]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-decden
[cm-decverp]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-decverp

`--cpi` names each pitch by an integer, and `--expanded` picks the
double-width pitch for it. On a level 2 printer the glyph width scales
with the pitch (RM 3.1.1), so half the pitch is double-width text.

| `--cpi` | Pitch    | DECSHORP | 8" line | `--expanded` | DECSHORP |
|---------|----------|----------|---------|--------------|----------|
| 10      | 10       | 1        | 80      | 5            | 5        |
| 12      | 12       | 2        | 96      | 6            | 6        |
| 13      | 13.2     | 3        | 105     | 6.6          | 7        |
| 15      | 15       | 9        | 120     | 8.25 (no 7.5)| 8        |
| 16      | 16.5     | 4        | 132     | 8.25         | 8        |
| 17      | 17.1     | 11       | 136     | 8.55         | 12       |
| 18      | 18       | 13       | 144     | 9            | 14       |

DECSHORP resets both margins to the sheet edges and rounds the print
position rightward (RM 7-46): re-send DECSLRM after it.

| `--lpi` | 6 | 8 | 12 | 2 | 3 | 4 |
|---------|---|---|----|---|---|---|
| DECVERP | 1 | 2 | 3  | 4 | 5 | 6 |

## 4. Page (Table C-3)

| Bytes           | Mnemonic                        | Function                                  | CLI option         |
|-----------------|---------------------------------|-------------------------------------------|--------------------|
| `CSI Pl ; Pr s` | [DECSLRM][cm-decslrm] (RM 7-50) | Margins: columns from 1 at the current pitch; 0 = unchanged | `--margins L,R` |
| `CSI Pn t`      | [DECSLPP][cm-decslpp] (RM 7-48) | Lines per page                            | `--page-lines N`   |

[cm-decslrm]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-decslrm
[cm-decslpp]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-decslpp

## 5. Graphic rendition (Table C-5)

[SGR][cm-sgr] `CSI Ps m` (RM 7-77). Private parameters (`?4` …) are
never mixed with standard ones in one sequence.

| Ps on / off  | Attribute           | CLI option                |
|--------------|---------------------|---------------------------|
| 0            | All attributes off  | `--attrs-off`             |
| 1 / 22       | Bold                | `--bold on\|off`          |
| 3 / 23       | Slant (italic)      | `--italic on\|off`        |
| 4 / 24       | Underline           | `--underline on\|off`     |
| 21 / 24      | Double underline    | `--double-underline on\|off` |
| 9 / 29       | Strike-through      | `--strike on\|off`        |
| 53 / 55      | Overline            | `--overline on\|off`      |
| ?4, ?5 / ?24 | Superscript, subscript / off | `--script super\|sub\|none` |
| 30-36        | Text colour: black, red, green, yellow, blue, magenta, cyan | `--colour NAME` |

24 ends single and double underline alike.

Colour needs the colour ribbon (LA75R-KC). Neither Appendix C nor the
RM documents a text-colour command in DEC mode; SGR 30-36 is the ANSI
choice other DEC colour printers use, and is still to be confirmed on
the LA75 Plus (section 10). Black is SGR 30, not 39, in case only 30-37
are known.

[cm-sgr]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-sgr

## 6. Modes (Tables C-4, C-10)

| Bytes              | Mnemonic                          | Set means                     | CLI option               |
|--------------------|-----------------------------------|-------------------------------|--------------------------|
| `CSI 20 h` / `l`   | [LNM][cm-lnm] (RM 7-68)           | LF also returns the carriage  | `--lnm on\|off`          |
| `CSI ? 40 h` / `l` | [DECCRNLM][cm-deccrnlm] (RM 7-24) | CR also feeds a line          | `--crnlm on\|off`        |
| `CSI ? 7 h` / `l`  | [DECAWM][cm-decawm] (RM 7-19)     | Autowrap at the right margin  | `--autowrap on\|off`     |
| `CSI ? 41 h` / `l` | [DECUPM][cm-decupm] (RM 7-57)     | Unidirectional printing       | `--unidirectional on\|off` |

[cm-lnm]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-lnm
[cm-deccrnlm]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-deccrnlm
[cm-decawm]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-decawm
[cm-decupm]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-decupm

## 7. Character sets (Tables C-7, C-11)

| Bytes          | Mnemonic                       | Function                          | CLI option |
|----------------|--------------------------------|-----------------------------------|------------|
| `ESC ( F` … `ESC + F` | [SCS][cm-scs] (RM 7-73) | 94-character set into G0 … G3    | `--designate G,FINAL` |
| `ESC - F` … `ESC / F` | SCS                     | 96-character set into G1 … G3    | `--designate96 G,FINAL` |
| `SI`           | [LS0][cm-ls] (RM 7-69)         | G0 into GL                        | `--ls0`    |
| `SO`           | LS1                            | G1 into GL                        | `--ls1`    |
| `ESC ~`        | LS1R                           | G1 into GR                        | `--ls1r`   |
| `ESC N`        | SS2                            | Next character from G2            | `--ss2`    |
| `ESC O`        | SS3                            | Next character from G3            | `--ss3`    |

[cm-scs]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-scs
[cm-ls]: ../reference/la75plus/ppl2-manual/chapter-7-command-dictionary.md#cmd-ls-ls-r-ss

Finals used (Table C-11): `B` ASCII, `0` DEC Special Graphics, `>` DEC
Technical, `%5` DEC Supplemental, and for the 96-character sets `A` ISO
Latin-1, `B` Latin-2, `L` Cyrillic, `F` Greek, `H` Hebrew, `M` Latin-5
(`B` and `L` need the optional cartridge, Table C-11 note 3).
`--charset NAME` designates the ISO 8859 set into G1 and invokes it into
GR in one go (`ESC - A ESC ~` for ISO-8859-1).

## 8. How decppmd uses them

- **Prologue:** DECSTR; SGR 0; LNM and DECCRNLM reset; ASCII into G0
  and SI; the `--charset` set into G1 and LS1R; DEC Special Graphics
  into G2 and DEC Technical into G3; DECDEN, DECSHORP, DECSLRM (with
  margins) and DECVERP.
- **End:** FF, then SGR 0. Not DECSTR: its conditional form feed would
  eject the page after `--no-ff`.
- **Headings:** H1 and H2 are the expanded pitch + bold (there is no
  double height); H3 is bold + underline. With `--colour`, H1 is red,
  H2 green and H3 magenta; H4-H6 stay black.
- **Colour (`--colour`):** link text is cyan (SGR 36). A link inside a
  heading goes back to the heading's colour after it; links in table
  cells are not coloured. Without `--colour` no colour is ever sent.
- **Spans:** emphasis = slant, `~~strike~~` = strike-through, link text
  = double underline, but single underline inside bold text, H3 included:
  on the LA75 Plus bold with double underline prints the rest of the line
  about 3 mm lower (`tests/dec-baseline-test.sh`). Single underline is
  put back after a link inside an underlined heading.
- **Code:** 17.1 cpi and draft; tables step through the pitches to the
  first that fits. Every DECSHORP is followed by DECSLRM scaled to the
  new pitch.
- **Substitutes:** `‘ ’ ′` print as `'`, `‚` as `,`, and the diagonals
  `╱ ╲ ╳` as `/ \ X`. All other box drawing (U+2500-257F) prints as the
  light line or join with the same arms, as DEC Special Graphics has no
  heavy, double or dashed forms.
- **Characters** `--charset` lacks: box drawing, `≤ ≥ ≠ π £ ·`, `◆ ▒`
  through SS2 (DEC Special Graphics, RM Figure A-3); Greek, maths and
  arrows through SS3 (DEC Technical, RM Figure A-4). Each counts as one
  column. Anything else falls back to iconv's transliteration.

## 9. Not supported

- Fonts (SGR 10-19 typestyles), DECDLD downline-loaded fonts.
- Tabs (DECHTS etc.), reports (DSR, DA, DECFSR).
- Sixel graphics (RM chapter 5) in `decpp`/`decppmd`. `tools/pbm2sixel.py`
  converts a PBM bitmap to sixels (with `--colour`, a PPM to DECGCI
  colour sixels) and `tests/dec-sixeltest.py` prints a sixel test page;
  see the second table in section 10.
- 8-bit C1 controls: everything is sent in 7-bit form.

## 10. To confirm on the LA75 Plus

`tests/dec-testpage.sh` prints a page that exercises the commands above,
then a Markdown sample through `decppmd`. Start with the printer in X24E
mode (the parallel port's default) so the first item is tested too.
Check these items in particular:

| Item                                | What to look for                                                   | Result |
|-------------------------------------|--------------------------------------------------------------------|--------|
| DECSTR from X24E                    | The page starts cleanly, with no `[!p` junk; DEC indicator on      |        |
| DECSTR conditional form feed        | No blank page ejected before the test page                         |        |
| DECSHORP pitches                    | Every `[---]` bar spans ruler columns 1-20 (2")                    |        |
| Expanded pitch                      | A..J at 5 cpi are double-width glyphs spanning columns 1-20        |        |
| Mid-line pitch change               | The `X` sits under ruler column 21                                 |        |
| DECDEN 2 vs 3                       | Do LQ and NLQ look different?                                      |        |
| SGR attributes                      | Slant, double underline, strike-through and overline all print     |        |
| SGR 24 then 4                       | Single underline resumes after the double-underlined word          |        |
| DEC Special Graphics at 6 lpi       | Box lines join across and down with no gaps                        |        |
| DECSLRM after DECSHORP              | The 10 and 12 cpi margin lines share a left edge (column 11)       |        |
| DECSHORP resets margins             | The line without re-sent margins starts at column 1                |        |
| Heading margin rounding (`decppmd`) | With `--left-margin 5`, H1 starts 0.1" left of body text           |        |
| DEC Technical via SS3               | Arrows, `≤ ≥ ≠ √ ∑ π` and the Greek line are correct               |        |
| ISO Latin-1 in GR                   | `é ñ ß ©` and the rest of the Latin-1 line are correct             |        |
| Colour (`COLOR=1`)                  | SGR 31-36 print in colour with a colour ribbon                     | Works; blue looks almost black |
| Colour back to black (`COLOR=1`)    | After cyan, both SGR 30 and SGR 39 print black                     |        |
| `decppmd --colour` (`COLOR=1`)      | Green heading with a cyan link, then green again; cyan body link   | Works (with blue links, since changed to cyan) |

`tests/dec-charmap.py` prints a character conversion chart: the DEC
character sets by code position, then Unicode block by block with what
`decppmd` prints for each character and the route taken (`--charset`
set, DEC Special Graphics, DEC Technical, iconv fallback or `?`). It
probes `bin/decppmd`, so it always matches the build; iconv fallbacks
differ between systems. `--text` writes the same chart in UTF-8, with
the real characters, to compare against the paper.

| Item                                | What to look for                                                   | Result |
|-------------------------------------|--------------------------------------------------------------------|--------|
| Character chart (`dec-charmap.py`)  | GR, SS2 and SS3 glyphs match the characters in `--text`            |        |
| Character chart, box sample         | Light box lines join across and down                               |        |

`tests/dec-sixeltest.py` prints a sixel graphics page (RM chapter 5).
Each test is numbered on the page:

| Item                                | What to look for                                                   | Result |
|-------------------------------------|--------------------------------------------------------------------|--------|
| 1. Sixel bit order                  | Short lines slope down to the right (`\\\\`), bit 0 at the top     | OK     |
| 2. DECGRI, DECGCR, start position   | Three equal 1" bars from the 2" mark; the `$` bar is solid         | OK     |
| 3. Ps1 grid macros 0-9              | Bar widths 1.0, 1.0, 0.4, 0.6 ... 1.8" (RM Table 5-1)              | OK     |
| 4. Pn3 4 + DECGRA 1:1 (180 dpi)     | A 1" square with a round circle (0.1" = Pn3 read as centipoints)   | OK     |
| 5. DECGRA 2:1                       | 0.5" wide, 1" tall                                                 | OK     |
| 6. Grey ramp                        | Nine even steps, no banding between head passes                    | OK     |
| 7. Mandelbrot picture               | 4 x 2.5", text resumes below it                                    | OK     |
| 8. DECGCI colour (`--color`)        | Seven colour squares with a colour ribbon                          |        |
| 9. Test card (`dec-sixel-image.sh`) | 6 x 4"; round circles, 1-8 dot lines distinct, smooth gradients    | OK     |
| 10. Colour image (`COLOUR=1 dec-sixel-image.sh IMAGE`) | Recognisable colours, passes line up, no smearing of black into yellow | |

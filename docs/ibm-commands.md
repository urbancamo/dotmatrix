# Supported IBM Proprinter X24E Commands

This table lists the IBM Proprinter X24E commands implemented by `ibmpp`
(and used by `ibmppmd`). Each command is checked against Appendix D
("IBM Proprinter X24E Quick Reference") of the
[DEC LA75 Plus manual](../reference/la75plus/LA75EUG1.pdf)
([Markdown version](../reference/la75plus/manual/appendix-d-ibm-proprinter-x24e-quick-reference.md)); the
table number is given for each group. Only true X24E commands are
emitted, none of the PP-404's "native" `ESC [` extensions.

`P1`, `P2`, … are numeric parameters emitted as **raw bytes** (not ASCII
digits). Bytes are shown in hex.

> **Not Epson.** Several bytes mean something different from ESC/P:
> `ESC P` is proportional (not pica), `ESC 5` is auto line feed,
> `ESC G` / `ESC H` are NLQ on/off on the LA75 (not double-strike) and
> `DC2` selects pica (not cancel-condensed). Never mix `escp` and
> `ibmpp` output in one stream.

## 1. Control characters (Table D-2)

| Hex | Mnemonic | Function                              | CLI option                   |
|-----|----------|---------------------------------------|------------------------------|
| 07  | BEL      | Beeper                                | `--bell`                     |
| 08  | BS       | Backspace                             | `--bs`                       |
| 09  | HT       | Horizontal tab                        | `--ht`                       |
| 0A  | LF       | Line feed                             | `--lf`                       |
| 0B  | VT       | Vertical tab                          | `--vt`                       |
| 0C  | FF       | Form feed                             | `--ff`                       |
| 0D  | CR       | Carriage return                       | `--cr`                       |
| 0E  | SO       | Double width, one line                | `--double-width-line`        |
| 0F  | SI       | Condensed (17.1 cpi)                  | `--condensed`, `--cpi 17`    |
| 11  | DC1      | Select printer                        | `--select`                   |
| 12  | DC2      | 10 cpi (also cancels SI)              | `--pica`, `--cpi 10`         |
| 13  | DC3      | Deselect printer                      | `--deselect`                 |
| 14  | DC4      | Cancel double width, one line         | `--cancel-double-width-line` |
| 18  | CAN      | Cancel data                           | `--cancel`                   |

## 2. Terminal management (Table D-3)

| Sequence                          | Function                             | CLI option              |
|-----------------------------------|--------------------------------------|-------------------------|
| `1B 40`                           | Reset to X24E set-up defaults (`ESC @`) | `--init`, `-i`, `--reset` |
| `1B 5B 54 04 00 00 00 Ph Pl`      | Code-page switching (`ESC [ T`), number MSB first | `--code-page N` |

Code pages accepted by `--code-page`: 437, 850, 860, 863, 865, 857, 220
(Spain), 210 (Greece), 190 (German GS); 852 and 866 need the optional
font cartridge.

## 3. Pitch and print quality (Tables D-2, D-5)

| Sequence     | Function                                | CLI option                     |
|--------------|-----------------------------------------|--------------------------------|
| `12`         | 10 cpi                                  | `--pica`, `--cpi 10`           |
| `1B 3A`      | 12 cpi (`ESC :`)                        | `--elite`, `--cpi 12`          |
| `0F`         | 17.1 cpi condensed                      | `--condensed`, `--cpi 17`      |
| `1B 50 P1`   | Proportional off/on (`ESC P`)           | `--proportional off\|on`       |
| `1B 47`      | NLQ on (`ESC G`)                        | `--quality lq`                 |
| `1B 48`      | NLQ off (`ESC H`)                       | `--quality draft`              |
| `1B 49 P1`   | Print mode: quality and pitch together  | `--print-mode Q[,CPI]`         |

`ESC I` values (Table D-5):

| `--print-mode`  | P1   | Result           |
|-----------------|------|------------------|
| `draft,10`      | `00` | Draft, 10 cpi    |
| `lq,10`         | `02` | LQ, 10 cpi       |
| `proportional`  | `03` | Proportional LQ  |
| `draft,12`      | `08` | Draft, 12 cpi    |
| `lq,12`         | `0A` | LQ, 12 cpi       |
| `draft,17`      | `10` | Draft, 17 cpi    |
| `lq,17`         | `12` | LQ, 17 cpi       |

`SI` is ignored at 12 cpi (Table D-6, "Compressed, 12 cpi → 12 cpi"):
select `--pica` first to reach 17 cpi from elite.

## 4. Character style (Table D-5)

| Sequence                     | Function                               | CLI option                   |
|------------------------------|----------------------------------------|------------------------------|
| `1B 45` / `1B 46`            | Emphasized (bold) on / off             | `--bold on\|off`             |
| `1B 2D P1`                   | Underline off / on                     | `--underline off\|on`        |
| `1B 5F P1`                   | Overline off / on                      | `--overline off\|on`         |
| `1B 57 P1`                   | Continuous double width off / on       | `--double-width off\|on`     |
| `1B 5B 40 04 00 00 00 P1 P2` | Character size (`ESC [ @`)             | `--double-height on\|off`    |
| `1B 53 00` / `1B 53 01`      | Superscript / subscript                | `--script super\|sub`        |
| `1B 54`                      | Cancel super/subscript                 | `--script none`              |
| `1B 72 P1`                   | Colour (`ESC r`), needs colour ribbon  | `--color NAME`               |

`ESC [ @`: P1 high nibble = line spacing, low nibble = character height,
P2 = character width; each is 0 (unchanged), 1 (single) or 2 (double).
Appendix D omits this layout, so it is taken from the PP-404 manual
(Appendix E); `--double-height on` sends `02 00`, `off` sends `01 00`.

Colours for `--color` (`--colour` also accepted): black 0, magenta 1,
cyan 2, blue 3, yellow 4, red 5, green 6.

## 5. Vertical form handling (Tables D-4, D-7)

| Sequence          | Function                                   | CLI option                   |
|-------------------|--------------------------------------------|------------------------------|
| `1B 30`           | 1/8" line spacing (`ESC 0`)                | `--line-spacing 1/8`, `--lpi 8` |
| `1B 31`           | 7/72" line spacing (`ESC 1`)               | `--line-spacing 7/72`        |
| `1B 41 P1 1B 32`  | n/72" line spacing (`ESC A` then `ESC 2`)  | `--line-spacing-72 N`, `--lpi N`, `--line-spacing 1/6` |
| `1B 33 P1`        | n/216" line spacing (`ESC 3`)              | `--line-spacing-216 N`       |
| `1B 4A P1`        | Feed n/216" once (`ESC J`)                 | `--feed-216 N`               |
| `1B 34`           | Set top of form here (`ESC 4`)             | `--top-of-form`              |
| `1B 35 P1`        | Auto LF after CR off / on (`ESC 5`)        | `--auto-lf off\|on`          |
| `1B 43 P1`        | Form length in lines                       | `--page-lines N`             |
| `1B 43 00 P1`     | Form length in inches                      | `--page-inches N`            |
| `1B 4E P1`        | Skip perforation, P1 lines                 | `--skip-perf N`              |
| `1B 4F`           | Cancel perforation skip                    | `--no-skip-perf`             |
| `1B 42 00`        | Clear vertical tabs                        | `--clear-vtabs`              |

`ESC A` only *stores* the spacing; `ESC 2` makes it active, so `ibmpp`
always sends the pair. `--lpi N` sends `ESC A (72/N) ESC 2`, except
`--lpi 8`, which sends `ESC 0`.

The units above (n/72", n/216") assume the LA75 set-up option
**X24 9 "Alternate Graphic Mode"** is off (the default). With AGM on,
`ESC A` becomes n/60" and `ESC 3` / `ESC J` n/180" (Table D-8).

## 6. Horizontal form handling (Table D-5)

| Sequence       | Function                                  | CLI option              |
|----------------|-------------------------------------------|-------------------------|
| `1B 58 P1 P2`  | Left and right margin (`ESC X`)           | `--margins L,R`         |
| `1B 64 nL nH`  | Move right n/120" (`ESC d`)               | `--h-rel N`             |
| `1B 44 00`     | Clear horizontal tabs                     | `--clear-htabs`         |
| `1B 52`        | Default horizontal tabs (`ESC R`)         | `--default-htabs`       |
| `1B 55 P1`     | Bidirectional / unidirectional            | `--unidirectional off\|on` |

## 7. Character set (Table D-9)

| Sequence | Function              | CLI option     |
|----------|-----------------------|----------------|
| `1B 37`  | Character set 1 (A)   | `--char-set 1` |
| `1B 36`  | Character set 2 (B)   | `--char-set 2` |

## 8. Not supported

The X24E has no italic, double-strike, font selection, absolute
positioning or justification, so `ibmpp` has no `--italic`,
`--double-strike`, `--font`, `--h-pos`/`--v-pos` or `--justify`, and
`ibmppmd` underlines italic text.

Not mapped to options (send them with `--raw` if needed):

* Bit-image graphics (`ESC K/L/Y/Z`, `ESC [ g`, AGM `ESC *`)
* Downloadable characters (`ESC =`), all-characters printing (`ESC \`,
  `ESC ^`)
* Tab tables with stops (`ESC B` / `ESC D` with parameters)
* Sheet feeder (`ESC EM`), vertical units (`ESC [ \`)
* Protocol switching (`ESC [ ? 58 h/l`, `ESC % =`, `ESC % @`): on the
  LA75 Plus the X24E protocol is normally tied to the parallel port

## 9. To confirm on the LA75 Plus

`tests/ibm-testpage.sh` prints a page that exercises every command
above. Check these items in particular:

| Item                              | What to look for                                      | Result |
|-----------------------------------|-------------------------------------------------------|--------|
| `ESC X` margin numbering          | Does `--margins 5,75` start text at column 5 or 6?    |        |
| `ESC [ @` double height           | Correct height; does it overlap the line above?       |        |
| `ESC G` vs `ESC I 02`             | Same letter quality?                                  |        |
| `ESC 3` / `ESC J` units           | 36/216" = 1/6"?                                       |        |
| Code page switching               | CP850 line shows the expected accented letters        |        |

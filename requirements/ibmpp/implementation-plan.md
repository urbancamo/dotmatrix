# ibmpp / ibmppmd — Implementation Plan

Source requirement: [docs/ibm-proprinter-x24e.md](../../docs/ibm-proprinter-x24e.md)

Add IBM Proprinter X24E support as an alternative to ESC/P 2, via two new
executables that mirror the existing pair:

| Epson (existing) | IBM Proprinter X24E (new) |
|------------------|---------------------------|
| `escp`           | `ibmpp`   — low-level control-code emitter |
| `escpmd`         | `ibmppmd` — Markdown filter |

## Target hardware

- **DEC LA75 Plus**, 80-column (8" printable), in its IBM Proprinter X24E
  emulation. The printer's other mode is DEC (ANSI/DEC LA) protocol, which
  is out of scope here.
- **Primary command reference:** Appendix D "IBM Proprinter X24E Quick
  Reference" of
  [reference/la75plus/LA75EUG1.pdf](../../reference/la75plus/LA75EUG1.pdf)
  ([Markdown version](../../reference/la75plus/manual/appendix-d-ibm-proprinter-x24e-quick-reference.md))
  (pages D-1 to D-8). Every command we emit is cited to its Appendix D
  table. Where Appendix D and the PP-404 manual disagree, Appendix D wins.
- Secondary reference: Appendix E of
  [reference/pp404/137-404OPGB.PDF](../../reference/pp404/137-404OPGB.PDF)
  (PP-404's 4207/4208 XL24 emulation). Use it only for parameter detail
  that Appendix D omits (e.g. the `ESC [ @` P1/P2 bit layout).
- **Strict X24E only.** No PP-404 "Native Command" `ESC [ … <letter>`
  extensions (SGR, CPL, SPQ, VPA/HPA, barcodes): the LA75 Plus does not
  list them in X24E mode.

## Key differences from ESC/P that drive the design

| Function            | ESC/P                    | X24E                                    |
|---------------------|--------------------------|-----------------------------------------|
| Reset               | `ESC @`                  | `ESC @` (resets to X24E power-up/set-up state) |
| 10 / 12 / 17 cpi    | `ESC P` / `ESC M` / `SI` | `DC2` / `ESC :` / `SI`                  |
| 15 cpi              | `ESC g`                  | not available                           |
| Cancel condensed    | `DC2`                    | `DC2` = select pica; restore body pitch |
| Draft / LQ          | `ESC x n`                | `ESC I n` (also encodes pitch)          |
| Double-strike       | `ESC G` / `ESC H`        | **not available**: on the LA75 `ESC G`/`ESC H` = NLQ on/off |
| Proportional        | `ESC p n`                | `ESC P n` (Epson's pica code!)          |
| Italic              | `ESC 4` / `ESC 5`        | not available                           |
| Font by name        | `ESC k n`                | not available                           |
| Margins             | `ESC l n`, `ESC Q n`     | `ESC X l r` (single command)            |
| 6 lpi / n/72"       | `ESC 2` / `ESC A n`      | `ESC A n` then `ESC 2` to activate      |
| Double height       | `ESC w n`                | `ESC [ @ EOT NUL NUL NUL P1 P2`         |
| Auto LF after CR    | n/a                      | `ESC 5 n`                               |
| Overline            | n/a                      | `ESC _ n`                               |
| Colour              | `ESC r n`                | `ESC r n` (0–6), `ESC b/c/m/y`; needs a colour ribbon |
| Code page           | `ESC t n`                | `ESC [ T 04 00 00 00 hi lo` (437, 850, 860, 863, 865, 220, 210, 857, 190; 852/866 with a cartridge) |
| Bell                | `BEL`                    | `BEL`                                   |
| Bold, underline, `ESC W`, SO/DC4, SI, tabs, `ESC C`, `ESC N`/`ESC O`, super/subscript | identical | identical |

`ESC 3 n` and `ESC J n` are in 1/216" units on the X24E, not 1/180".
`ESC A n` is n/72". Both change to 1/180" and 1/60" if the LA75 set-up
option **X24 9 "Alternate Graphic Mode"** is selected; we require it to
be off (the factory default).

`ESC I n` values on the LA75 Plus (Table D-5): `00` draft 10, `02` LQ 10,
`03` proportional 10, `08` draft 12, `0A` LQ 12, `10` draft 17, `12` LQ 17.
The `04`/`06`/... "downloaded" variants are out of scope.

### What the LA75 Plus does *not* offer in X24E mode

Italic, strike-through and double underline exist on the printer only in
**DEC (PPL2) mode**, via `CSI 3 m` / `CSI 9 m` / `CSI 21 m` (Table C-5).
X24E mode has no equivalent. See design decision 4.

## Design decisions

1. **CR/LF translation.** Unix text uses bare LF; the X24E needs CR LF.
   - Translation is applied **only to text and to line-ending bytes the
     filter itself generates**, never to escape-sequence parameters
     (`ESC A 10`, `ESC J 10` etc. contain 0x0A and must pass unchanged).
   - Bare `\n` → `\r\n`; an existing `\r\n` is left alone (no `\r\r\n`).
   - The prologue sends `ESC 5 0` so the printer does not add its own LF
     on CR. The LA75 set-up option **X24 2 "Auto LF on CR"** has the same
     effect, and `ESC 5 0` overrides it.
   - The LA75 also has set-up option **X24 3 "Auto CR on LF"**, which
     would make the translation unnecessary. We don't rely on it, because
     it's off by default and other X24E printers lack it. With it on, our
     CR LF still prints correctly (CR CR LF is harmless).
2. **Init = `ESC @` + explicit state.** `ESC @` resets to the *set-up*
   defaults, which the user may have changed (e.g. Emphasized, 12 cpi,
   Auto LF). So `ibm_init()` emits `ESC @` followed by the body state the
   tool actually wants: `ESC 5 0`, `ESC I <quality|pitch>`,
   `ESC A 12 ESC 2` (6 lpi), `ESC F`, `ESC - 0`, `ESC W 0`, `ESC T`.
   `ibmpp --init` emits only `ESC @`, like `escp --init`.
3. **Pitch and quality are coupled.** `ESC I n` sets both
   (bit 1 = LQ, bit 3 = 12 cpi, bit 4 = 17 cpi, bit 0 = proportional), so
   the IBM emitters take both and emit one `ESC I`. `DC2`/`ESC :`/`SI`
   are also available as standalone pitch changes.
4. **Italic and strike-through fallback.** By default, `*emphasis*`
   renders as underline in `ibmppmd`. `~~strike~~` keeps `escpmd`'s
   existing underline mapping. Bold, headings etc. keep their existing
   mappings.
   Switching to DEC mode for italic is not an option: in this setup DEC
   protocol is used on the serial port and X24E on the parallel port.
5. **Pitches are 10, 12, 17.** 15 cpi is rejected by `ibmpp`; in
   `ibmppmd` the table fallback ladder becomes 10 → 12 → 17 (condensed).
6. **80-column defaults.** Effective widths: 10 cpi = 80, 12 cpi = 96,
   17 cpi = 136 columns. Default `HR` width 72 is unchanged.
7. **Character set.** `ibmppmd --charset` defaults to `CP437` (the
   Proprinter's native set) instead of `ISO-8859-1`. When `--charset`
   names a code page the LA75 supports (`CP850`, `CP860`, `CP863`,
   `CP865`, `CP857`), the prologue also emits `ESC [ T` to switch the
   printer to it, so transcoding and printer agree. `ibmpp` gains
   `--charset-1` / `--charset-2` (`ESC 7` / `ESC 6`) and `--code-page N`.
8. **Graphics** (`ESC K/L/Y/Z`) and **downloadable fonts** are out of
   scope, matching the Epson tools' current scope
   (see [requirements/escp/graphics-support.md](../escp/graphics-support.md)).

## Architecture

- `src/ibm_codes.h` / `src/ibm_codes.c` — stateless X24E byte emitters,
  mirroring `escp_codes`. Each function's comment cites its LA75
  Appendix D table. Shares the byte primitives (`escp_emit*`) rather than copying them.
- `src/ibmpp.c` — CLI, a sibling of `escp.c`. It's a separate file rather
  than shared code because the option sets differ substantially; option
  names match `escp` wherever the meaning is the same.
- `src/md_printer.h` — the `md_printer_t` backend interface: a struct
  of function pointers for every operation the renderer needs (prologue,
  reset, ff, bold, italic, underline, double width/height, font,
  quality, cpi, condensed on/off), plus defaults, help text, the newline
  sequence and page geometry (`columns_at`, `table_style`).
  - A `NULL` `italic` makes the renderer fall back to underline, sharing
    the underline depth so nested spans stay balanced.
  - A `NULL` `font` means the printer has no fonts: `--font` is rejected
    and the code/table font switch is skipped.
  - `src/md_escp.c` is the Epson backend (wraps `escp_codes`); its output
    is byte-identical to the pre-refactor `escpmd`.
  - `src/md_ibm.c` is the X24E backend (wraps `ibm_codes`).
- `escpmd.c` is backend-agnostic and compiled once. Each binary links one
  backend, which defines `const md_printer_t md_printer`:
  `escpmd` = `escpmd.o` + `md_escp.o`; `ibmppmd` = `escpmd.o` +
  `md_ibm.o` + `ibm_codes.o`. No `#ifdef`s.

## Implementation stages

Each stage leaves `make test` green.

1. **`ibm_codes` module** (new files only). *(done)*
   - `src/ibm_codes.{h,c}` covering every LA75 Appendix D command in
     scope.
   - Byte-level tests driven through `ibmpp` (stage 2), or a tiny test
     harness if stage 2 isn't ready yet.
2. **`ibmpp` CLI.** *(done)*
   - Options: `--init`, `--pica`/`--elite`/`--cpi 10|12|17`,
     `--quality draft|lq` (`ESC H`/`ESC G`, leaves pitch alone),
     `--print-mode draft|lq[,CPI]|proportional` (`ESC I`, sets both),
     `--proportional`, `--bold`, `--underline`, `--overline`,
     `--color NAME` (`ESC r n`), `--bell`, `--code-page N`,
     `--double-width`, `--double-height`, `--script super|sub|none`,
     `--lpi`, `--line-spacing 1/6|1/8|7/72`, `--line-spacing-72`,
     `--line-spacing-216`, `--feed-216`, `--top-of-form`, `--page-lines`,
     `--page-inches`, `--skip-perf`/`--no-skip-perf`, `--margins L,R`
     (`ESC X`), `--h-rel`, `--clear-htabs`/`--clear-vtabs`/
     `--default-htabs`, `--char-set 1|2`, `--unidirectional`,
     `--auto-lf on|off`, control bytes, `--raw`, `--text`.
   - Not offered because the X24E lacks them: `--italic`,
     `--double-strike`, `--font`, `--cancel-condensed` (use `--cpi`),
     absolute positioning, `--justify`.
   - `--crlf`: copy stdin to stdout translating bare LF → CR LF, for
     plain-text payloads (`cat notes.txt | ibmpp --crlf`). Document that
     it is for text, not for streams that already contain escape
     sequences.
   - Tests: `tests/ibm-cases.txt` (+ `tests/ibm-crlf.in`), run by the
     existing `tests/run.sh` with `ESCP=../bin/ibmpp
     CASES_FILE=ibm-cases.txt`.
3. **Backend refactor of `escpmd`.** *(done)*
   - Introduced `md_printer.h` / `md_escp.c` and routed every `escp_*`
     call, the newline bytes, the width table and the table pitch ladder
     through the backend.
   - Verified byte-identical: all `tests/md-cases` pass unchanged, and
     485 old-vs-new comparisons (every md-case and doc × 10 option sets,
     plus error and `-V` paths) showed no differences in output or exit
     code.
4. **`ibmppmd`.** *(done)*
   - `src/md_ibm.c` linked with `escpmd.o` gives:
     - CR LF line endings;
     - italic → underline (`~~strike~~` stays underline);
     - no `--font`;
     - `--cpi 10|12|17` and `--lpi` up to 72;
     - CP437 default, and `ESC [ T` when `--charset` names a supported
       code page (`CP850`, `IBM865`, ...);
     - word-wrap at the 80-column carriage by default
       (`wrap_by_default`);
     - a 10 → 12 → 17 table ladder, where 17 is selected with `SI`;
       `--page-width` is scaled per pitch.
   - Prologue: `ESC @`, `ESC 5 0`, `ESC F`, `ESC [ @ … 01 01` (single
     size), `ESC I`, line spacing, optional `ESC [ T` and `ESC X`. It
     pins every set-up option `ESC @` might restore.
   - Code blocks: `SI` + `ESC H`, restored with `ESC G` + `DC2` (+
     `ESC :` at 12 cpi). At 12 cpi, `SI` is preceded by `DC2` because
     the X24E ignores `SI` at elite.
   - Shared renderer fix: double-width text (H1/H2) counts two columns
     per character when wrapping. This also changes `escpmd` output for
     long headings when a width is set (new case `wrap-heading`).
   - Tests: `tests/ibmmd-cases/` holds every md-case input plus IBM-only
     cases (`em-link-nested`, `param-0a`, `charset-850`,
     `charset-latin1`, `margin-left-only`, `code-elite`, `default-wrap`,
     `table-elite`, `table-condensed17`, `wrap-heading`).
     `run-md.sh` takes `NL=0d0a` for its built-in checks.
5. **Docs, build and hardware check.** *(done, except the printer run)*
   - `docs/ibm-commands.md`: each command → option → LA75 Appendix D
     table, plus a "To confirm on the LA75 Plus" checklist.
   - `docs/ibmpp.1`, `docs/ibmppmd.1`, and a README section.
   - Makefile `all`/`test`/`install`/`uninstall`/`clean` cover all four
     binaries and man pages.
   - Also fixed `escpmd.1`: `--no-ff` skips only the form feed; the
     final `ESC @` is skipped by `--no-init`.
   - `tests/ibm-testpage.sh` prints a one-page sample of every command
     (`COLOR=1` adds the colours). **Still to do:** run it on the
     LA75 Plus and fill in the checklist in `docs/ibm-commands.md`.

## Open risks

- Appendix D lists `ESC [ @` (double-wide/double-high) but omits the
  P1/P2 bit layout. We take it from PP-404 Appendix E; confirm on the
  hardware.
- In the PDF text, Appendix D's "Set Vertical Units" reads `ESC [ n …`;
  the `\` was probably lost in extraction (PP-404 lists `ESC [ \`). Not
  needed for the core features. Confirm before using.
- Epson meanings are easy to confuse with X24E ones: `ESC P n`
  (proportional), `ESC 5 n` (auto-LF), `ESC G`/`ESC H` (NLQ, not
  double-strike) and `DC2` (pica, not cancel-condensed). Tests must pin
  these bytes explicitly.

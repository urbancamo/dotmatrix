# decppmd: DEC PPL2 backend for the Markdown renderer — Implementation Plan

Status: **Approved 2026-11-28 — version 1 scope** (command map + Tier 1
items 1–3 below). Decisions are recorded under "Decisions".

Add a third backend to the shared Markdown renderer (`src/escpmd.c` +
`src/md_printer.h`) that drives the DEC LA75 Plus in its native
**DEC PPL2** protocol rather than IBM Proprinter X24E emulation. The main
gain is attributes the X24E mode lacks: **real italic** (algorithmic
slant), more pitches (up to 132 columns at 16.5 cpi), strike-through and
double underline.

| Epson          | IBM X24E      | DEC PPL2 (new)                           |
|----------------|---------------|------------------------------------------|
| `escp`         | `ibmpp`       | `decpp`: low-level emitter (slim)        |
| `escpmd`       | `ibmppmd`     | `decppmd`: Markdown filter               |
| `escp_codes.c` | `ibm_codes.c` | `dec_codes.c`                            |
| `md_escp.c`    | `md_ibm.c`    | `md_dec.c`                               |

## Target hardware and references

- **DEC LA75 Plus**, 80 columns at 10 cpi (8" printable), connected to the
  **parallel (Centronics) port**.
- DEC PPL2 works on the parallel port:
  - Set-up **Generic 1 "Protocol at Power-up"** is 1 = DEC, 2 = IBM, or
    3 = Port Dependent (serial = DEC, parallel = IBM). 3 is the factory
    default, so with factory settings the parallel port starts in X24E.
  - That doesn't matter, because DECSTR switches modes from software (see
    below).
- References:
  - **LA75 Plus manual, Appendix C** "DEC PPL2 Quick Reference"
    ([PDF](../../reference/la75plus/LA75EUG1.pdf),
    [Markdown](../../reference/la75plus/manual/appendix-c-dec-ppl2-quick-reference.md)).
    This says *which* commands the LA75 Plus supports.
  - **DEC PPL2 Programming Reference Manual**
    ([PDF](../../reference/la75plus/PPLV2PMB.PDF),
    [Markdown](../../reference/la75plus/ppl2-manual/README.md), "PPL2 RM" below). This gives each command's exact behaviour and side
    effects; Chapter 7 is the Command Dictionary.
  - Every command emitted is cited to Appendix C (support) and the PPL2
    RM page (semantics).
- Still unseen: the *Programming Supplement*, which the PPL2 RM defers to
  for the initial-state values table, supported pitches and colour
  support. The few points that depend on it are listed under stage 5.

## Facts from the PPL2 RM that shape the design

1. **Entering DEC mode.** DECSTR `ESC [ ! p` "returns to DEC PPL2
   regardless of the power-up protocol selected" (RM 7–54).
   - In X24E mode it is one of only three DEC sequences still honoured,
     and only in the exact 7-bit form `ESC [ ! p` (SOCS, RM 7–82).
   - So the prologue needs no ROCS: DECSTR alone switches mode *and*
     resets.
   - DECSTR performs a **conditional form feed** (RM 3–11): it ejects the
     page if anything has been printed on it, or if the head is not at
     line 1, column 1. At the start of a job on fresh paper it is a no-op.
2. **Double width = half pitch, and it is real.** "In level 2 printers,
   the software can vary the width of the character box (by changing the
   width of the current character spacing, which in turn scales the
   character size), but it cannot vary the height" (RM 3.1.1).
   - DECSHORP 5 cpi gives genuinely double-width glyphs.
   - PPL2 has **no** double-height, DECDWL, DECDHL or GSM command, so
     double height is not possible.
3. **DECSHORP side effects** (RM 7–46):
   - it resets the left and right margins to the sheet edges;
   - it rounds the active position *rightward* to a multiple of the new
     character width.

   So every pitch change (headings, tables, code) must re-send the
   margins, scaled to the new pitch. A switch to 5 cpi at an odd 10-cpi
   column gains a half-character gap, so double width should only start
   at the beginning of a line (which is how headings are rendered).
4. **DECSLRM** `CSI Pl ; Pr s` (RM 7–50):
   - margins are in **columns at the current pitch**, counted from 1;
   - 0 means "leave unchanged";
   - Pl > Pr is ignored;
   - the RM advises sending it only on a new page. Mid-page re-sends
     after DECSHORP need checking on the printer (stage 5).
5. **DECVERP** `CSI Ps z` gives only 2, 3, 4, 6, 8 and 12 lpi, plus a
   metric extension (RM 7–58). Arbitrary n/72" spacing is not available.
6. **SGR** (RM 7–77):
   - bold `1`/`22`, slant (italic) `3`/`23`, underline `4`/`24`,
     double underline `21`, strike-through `9`/`29`, overline `53`/`55`;
   - superscript `?4`, subscript `?5`, script off `?24`;
   - don't mix standard and private parameters in one SGR;
   - colour `30`–`39` is "an extension … may not be supported in all
     devices": out of scope until tested.
7. **Control bytes and character sets:**
   - Send all controls in 7-bit form (`ESC [` for CSI), so behaviour
     doesn't depend on DECAC1/DECTC1 (RM 7–15, 7–56).
   - Text must never contain 0x80–0x9F: with C1 accepted they are
     controls, and with DECTC1 they become C0 controls.
   - So `decppmd` only allows ISO 8859 charsets. ISO 8859 has no
     printable characters in 0x80–0x9F, so iconv output is safe.
   - Latin-1 is set up by designating it into G1 (`ESC - A`, SCS
     RM 7–73) and invoking G1 into GR (`ESC ~`, LS1R RM 7–69).
   - At power-up, GR holds G2, the User Preference set (DEC Supplemental
     by default), which is *not* Latin-1. So this step is required.
8. **SI and SO are LS0/LS1 locking shifts**, not condensed or
   double-width. The backend must never send them as styling.
9. **Mode switching back:** SOCS `ESC % =` selects X24E (RM 7–82), and
   X24E itself lists `ESC % =` as "Enter X24E" (LA75 manual Table D–3),
   so it is harmless to send in either mode.

## Command map

| Function | X24E (`md_ibm.c`) | DEC PPL2 (`md_dec.c`) | App. C / PPL2 RM |
|---|---|---|---|
| Enter mode + reset | `ESC @` | `ESC [ ! p` (DECSTR) | C–10 / 7–54, 7–82 |
| Line ends | CR LF | CR LF; pin LNM off `CSI 20 l`, DECCRNLM off `CSI ? 40 l` | C–4 / 7–68, 7–24 |
| Bold | `ESC E`/`F` | `CSI 1 m` / `CSI 22 m` | C–5 / 7–77 |
| Italic | none (underline) | `CSI 3 m` / `CSI 23 m` | C–5 / 7–77 |
| Underline | `ESC - n` | `CSI 4 m` / `CSI 24 m` | C–5 / 7–77 |
| Pitch | `DC2` / `ESC :` / `SI` | `CSI Ps w`: 10, 12, 13.2, 15, 16.5, 17.1, 18 cpi | C–4 / 7–45 |
| Double width | `ESC W n` | DECSHORP at half pitch (5, 6, 6.6, 8.25, 8.55, 9) | C–4 / 3–1, 7–45 |
| Double height | `ESC [ @ …` | **not available** → hook is NULL | — / 3–1 |
| Quality | `ESC G`/`H`, `ESC I n` | `CSI Ps " z` (DECDEN): 1 draft, 2 LQ, 3 NLQ | C–10 / 7–25 |
| Line spacing | `ESC A n ESC 2` | `CSI Ps z` (DECVERP): 2, 3, 4, 6, 8, 12 lpi | C–4 / 7–58 |
| Margins | `ESC X l r` | `CSI Pl ; Pr s` (DECSLRM), 1-based, re-sent after every DECSHORP | C–3 / 7–50 |
| Charset | `ESC [ T` code page | `ESC - F` + `ESC ~` (ISO 8859 96-sets) | C–7, C–11 / 7–73, 7–69 |
| Form feed | FF | FF | — / ch. 6 |

## Renderer interface changes (`md_printer.h`, `escpmd.c`)

1. `double_height` may be NULL. The renderer then skips it: H1 becomes
   double width + bold, H2 double width. This uses the same pattern as
   the existing `italic == NULL` fallback.
2. Optional `valid_lpi` hook (+ `lpi_list` for error messages). NULL
   keeps today's 1..`max_lpi` range check.
3. Optional `valid_charset` hook, so `decppmd` can reject non-ISO-8859
   `--charset` values.
4. `--cpi` stays an integer (decision 4):
   - 10, 12, 13 (= 13.2), 15, 16 (= 16.5, 132 col), 17 (= 17.1) and 18;
   - `columns_at` gives 80, 96, 105, 120, 132, 136 and 144;
   - help text documents the rounding.

`escpmd` and `ibmppmd` output must stay **byte-identical**. Check this by
diffing every md-case against binaries built from HEAD.

## PPL2-native features worth using (beyond parity)

The command map above only reproduces what `ibmppmd` already does. PPL2
can do more, and several of these features suit Markdown well. Each one
uses a command the LA75 Plus lists in Appendix C; where the renderer
needs changing, the change is an optional hook (NULL = today's
behaviour), so the Epson and IBM backends are unaffected.

### Tier 1: cheap, and clearly better output

1. **Real strike-through for `~~text~~`.**
   - Today `MD_SPAN_DEL` falls back to underline in every backend.
   - SGR `9`/`29` (RM 7–77) strikes the text through.
   - Hook: `strike(out, on)`.
2. **Links distinct from underline.**
   - Today links are plain underline, the same as `<u>` and the
     strike-through fallback.
   - Use **double underline** SGR `21`/`24` (RM 7–77).
   - Hook: `link(out, on)`; NULL = underline.
3. **Characters beyond Latin-1 via single shifts.**
   - Today iconv `//TRANSLIT` turns anything outside the output charset
     into an ASCII guess or `?`.
   - PPL2 can hold four sets at once: G0 ASCII, G1 Latin-1 (in GR),
     **G2 = DEC Special Graphics** (`ESC * 0`), **G3 = DEC Technical**
     (`ESC + >`).
   - Any single character can then be printed with **SS2** (`ESC N`) or
     **SS3** (`ESC O`) + one byte (LA75 Table C–7; RM 7–69, 7–73).
   - Coverage:
     - box drawing `─│┌┐└┘├┤┬┴┼`; `·` `◆` `±` `≤` `≥` `≠` `π` `°`;
     - arrows `← ↑ → ↓ ⇔ ⇒`;
     - maths `√ ∫ ∑ ∞ ≈ ≡ ∂ ∇ ⊂ ⊃ ∩ ∪ ∧ ∨ ¬`;
     - Greek `α`–`ω`, `Γ Δ Θ Λ Ξ Π Σ Φ Ψ Ω`.
   - Code blocks with `tree` output, box-drawing diagrams, and prose
     using `→` or `≤` then print properly.
   - Hook: `encode_char(out, codepoint)`, consulted before iconv. It
     returns 0 if the backend can't print the character, so iconv's
     fallback still applies.
4. **Ruled tables and horizontal rules with line-drawing characters.**
   - Today tables use ` | ` separators and a row of `-`/`=`, and `---`
     prints dashes.
   - DEC Special Graphics provides `q` ─, `x` │, `l k m j` corners and
     `t u v w n` tees and crosses. The RM says the Table A–1
     characters "connect when printed at any supported horizontal pitch,
     and at 6 lines/inch" (Appendix A.4). That gives a continuous rule
     and a real grid: `┌─┬─┐ │ ├─┼─┤ └─┴─┘`.
   - Wrap tables in **unidirectional printing** (DECUPM `CSI ? 41 h`,
     RM 7–57), so vertical lines line up between head passes.
   - Renderer change: a table-border abstraction (ASCII today, box when
     the backend offers it). This is the largest Tier 1 item.
   - Constraint: the lines only join at 6 lpi, so ruled tables need body
     `--lpi 6` (the default) and otherwise fall back to ASCII.

### Tier 2: worth doing, more work

5. **Superscript and subscript.**
   - Inline HTML `<sup>`/`<sub>` (md4c passes it as raw HTML) maps to
     SGR `?4`/`?5`/`?24` (RM 7–78), which prints half-height
     characters without disturbing line spacing.
   - Epson (`ESC S`) and X24E (`ESC S`) have script modes too, so this
     is a **renderer** feature that benefits all three backends.
6. **Images as sixel graphics.**
   - Today `![alt](file)` prints the alt text in italics.
   - The LA75 Plus prints sixel graphics (its specs list "Conformance
     Level-2 (for sixel graphics)"). `DCS 9 ; 0 ; 0 q` + sixel data + ST
     gives a 1:1 grid at 1/72" (RM Table 5–1).
   - Text state is fully restored afterwards (RM 5.6.3), and the image
     starts at the current text position, so indented images in lists
     work.
   - Keep it dependency-free: read **PBM/PGM/PPM** only, dither to 1
     bit, and scale to fit the page width. Users convert other formats
     with `pngtopnm`/ImageMagick, which suits the Unix pipeline.
   - Fall back to the alt text if the file is missing or unreadable.
   - Colour sixel (DECGCI) is possible later with a colour ribbon.
7. **Richer heading styles** from attributes X24E lacks:
   - H1 double width + bold;
   - H2 double width;
   - H3 bold + double underline;
   - H4 bold;
   - table header row underline + overline (SGR `53`).

   These are choices inside `md_dec.c` only.

### Tier 3: possible, low priority

8. **Bar codes:** a fenced block marked ` ```code39 ` printed with
   DECBAR/DECSBCA (LA75 Table C–10). Cheap, but a novelty.
9. **Colour:** SGR `30`–`37` is a PPL2 extension that Appendix C
   doesn't list. Test it on the printer with a colour ribbon first. If
   it works, links could print blue and headings in a colour.
10. **Top and bottom margins** (DECSTBM, RM 7–52), so pages skip the
    perforation automatically. This matches what X24E `ESC N` already
    offers, so it's parity, not new.

### Not useful here

- HPA/VPA, tabs and PLU/PLD: the renderer already lays out by columns,
  and SGR script is better than PLU/PLD.
- DSR/DA reports: the parallel port is effectively one-way.
- SGR 10–19 typestyles: the LA75 Plus's built-in typestyle list is in
  the Programming Supplement, which we don't have.
- DECDLD downloadable glyphs (e.g. `☐ ☑` for task lists): possible, but
  a font editor's worth of work.

**Suggested scope:** v1 = the command map above + Tier 1 items 1–3.
Item 4 (ruled tables) and Tier 2 follow as their own stages once the
backend exists; items 4–6 each need renderer work and their own goldens.

## Decisions (2026-11-28)

1. **Names:** `decpp` and `decppmd`, matching `ibmpp*`.
2. **Low-level CLI:** yes, a slim `decpp`. It covers pitch, quality, SGR
   attributes, margins, lpi, page length, charset, `--raw`, `--text` and
   `--crlf`, and gives byte-level tests plus a way to build the
   hardware test page, as `ibmpp` did.
3. **Mode hand-back: neither tool does it.**
   - `decppmd` enters DEC itself (DECSTR in its prologue) and leaves the
     printer in DEC.
   - `ibmppmd` is unchanged and does not send `ESC % =`.
   - The man pages and README say so. To print X24E after a DEC job, use
     the front-panel Protocol switch, power-cycle, or send `ESC % =`
     yourself (e.g. `ibmpp --raw "1B 25 3D"`).
4. **`--cpi` integers:** 10, 12, 13 (= 13.2), 15, 16 (= 16.5, 132 col),
   17 (= 17.1) and 18.

**Version 1 scope:** the command map plus Tier 1 items 1–3 (strike-through,
double-underlined links, characters beyond Latin-1). Tier 1 item 4 (ruled
tables) and Tier 2 are later stages.

Out of scope for version 1: ruled tables, sub/superscript, sixel
images, fonts (SGR 10–19), colour (SGR 30–39, until tested), DECDLD,
tabs, reports.

## Stages

### Stage 1: `dec_codes` module and `decpp` CLI

- `src/dec_codes.h/.c`: emitters on top of `escp_emit*`, citing the
  Appendix C table and PPL2 RM page for each.
  - `dec_csi(out, params, final)`.
  - Text and modes: `dec_sgr`, `dec_soft_reset`, `dec_lnm`,
    `dec_crnlm`.
  - Pitch and spacing: `dec_pitch(cpi_x10)`, `dec_density`,
    `dec_vertical_pitch(lpi)`.
  - Page: `dec_margins(l, r)`, `dec_page_lines`.
  - Charset: `dec_designate_94(g, final)` (`ESC ( ) * +`),
    `dec_designate_96(g, final)` (`ESC - . /`), `dec_ls0`, `dec_ls1r`,
    `dec_ss2`, `dec_ss3`.
  - SGR names for the `decpp` CLI: bold, italic, underline,
    double-underline, strike, overline, super/sub.
- Share `ibm_textn_crlf` as a neutral `textn_crlf`.
- `src/decpp.c` + `tests/dec-cases.txt` byte tests in `make test`.

### Stage 2: renderer interface changes

The four changes listed above, plus three optional hooks for Tier 1
(NULL keeps today's behaviour):

- `strike(out, on)` for `MD_SPAN_DEL`. NULL means underline, as now.
- `link(out, on)` for `MD_SPAN_A`. NULL means underline, as now.
- `encode_char(codepoint, buf)`, called for each non-ASCII code point
  that `--charset` **cannot** encode, before iconv would transliterate
  it.
  - The renderer decides membership itself, with a second iconv opened
    without `//TRANSLIT`, so the backend needs no charset knowledge.
  - The backend writes up to 8 bytes to `buf` and returns the count, or
    returns 0 to let iconv handle it. All but the last byte are
    zero-width (e.g. `ESC N`); the last is the printed byte.
  - Done: all four conversion sites (body text, code, table measuring
    and table wrapping) go through one `convert_utf8`, which returns the
    bytes plus a per-byte column mask. Wrapping and padding count
    columns from the mask, not bytes.

Then run the byte-identity check for `escpmd` and `ibmppmd`.

### Stage 3: `md_dec.c` and `decppmd`

- **Prologue:**
  1. `ESC [ ! p` (DECSTR);
  2. `CSI 0 m` all attributes off;
  3. `CSI 20 l` and `CSI ? 40 l` line-ending modes;
  4. `ESC ( B` ASCII into G0, `SI` (LS0) to invoke it into GL;
  5. `ESC - F` designate the charset into G1, `ESC ~` (LS1R);
  6. `ESC * 0` DEC Special Graphics into G2, `ESC + >` DEC Technical
     into G3, for single shifts.
  7. DECDEN, DECSHORP, DECVERP;
  8. DECSLRM, if margins are given.
- **Hooks:**
  - `bold`, `italic` and `underline` via SGR;
  - `quality` = DECDEN;
  - `cpi` and `condensed` = DECSHORP followed by re-sending DECSLRM;
  - `double_width` = DECSHORP at half the current pitch (+ DECSLRM);
  - `double_height` = NULL; `font` = NULL;
  - `strike` = SGR `9`/`29`; `link` = SGR `21`/`24` (double underline);
  - `encode_char`: look the code point up in two static tables, from
    Unicode to a DEC Special Graphics or DEC Technical byte (RM Appendix
    A.3, A.4), and write `ESC N` or `ESC O` + that byte. Return 0 if it
    isn't in either table. (The renderer only asks about characters the
    output charset lacks.)
  - `reset` = DECSTR; `ff` = FF.

  The backend keeps the current pitch and the body margins in columns,
  so it can re-scale DECSLRM: margin columns × new cpi ÷ body cpi.
- **Table ladder:** body pitch → 12 → 13.2 → 15 → 16.5 → 17.1 → 18, the
  first that fits. Condensed is never requested.
- **`--no-init`:** must be documented. Without DECSTR the printer may
  still be in X24E, which would print the escape sequences as junk.
- `tests/decmd-cases/`:
  - all md inputs, with goldens hand-verified for the prologue, italic,
    headings, the table ladder and charset;
  - plus `--lpi 5` rejected, `--charset CP437` rejected, é → `E9` with
    the GR set-up, a 132-column table, margins re-sent after a heading;
  - Tier 1: `~~del~~` → `CSI 9 m`…`CSI 29 m`; a link → `CSI 21 m`…
    `CSI 24 m`; `→ ≤ π ─ │ ┼` → SS2/SS3 bytes; a line of box-drawing
    characters wraps at the right column (one column each); an unmapped
    character (e.g. `☃`) still goes through iconv's fallback.
- Run under `make test` with `NL=0d0a`.

**As built (2026-11-28)**, differences from the above:

- `reset` is `CSI 0 m`, not DECSTR. DECSTR's conditional form feed
  would eject the page after `--no-ff`.
- Two more optional hooks: `setup(body)`, called even with `--no-init`
  so the backend knows the body pitch and margins; and `quality_help`
  for `draft|lq|nlq` in help and errors.
- `condensed` (code) is 17.1 cpi, or the body pitch if that is
  narrower. Inside double width it becomes the expanded 8.55 cpi.
- `link` off is SGR 24, which also ends single underline, so the backend
  re-sends SGR 4 when a link closes inside underlined text (H3).
- Margins re-scaled to a pitch round down: a 5-column margin at 10 cpi
  is 2 columns at 5 cpi (0.4" instead of 0.5"). Check on the test page.
- Charset membership for `encode_char` is a round trip through iconv
  and back. macOS libiconv transliterates even without `//TRANSLIT`, and
  opening a non-transliterating ASCII descriptor breaks the `//TRANSLIT`
  one.
- `tests/decmd-cases/`: the `ibmmd-cases` inputs (bar `charset-850` and
  `param-0a`) plus 14 PPL2 cases; `reject.txt` lists refused arguments.
  With control sequences stripped, 47 of the 51 shared cases print the
  same text as `ibmppmd`; the other 4 differ only by charset (é, §).

### Stage 4: docs and install

- `docs/dec-commands.md`: command table with App. C / RM citations, plus
  a "to confirm on the LA75 Plus" checklist.
- `docs/decppmd.1` (+ `decpp.1`), README section, Makefile
  install/uninstall/clean.
- Document decision 3: `decppmd` leaves the printer in DEC, and how to
  get back to X24E.

### Stage 5: hardware test page

`tests/dec-testpage.md`, printed with
`decppmd tests/dec-testpage.md > /dev/lp0`. It checks the points the
manuals leave to the Programming Supplement or call device-dependent:

- DECSTR switches an X24E-mode printer to DEC over parallel (DEC LED on).
- 5 cpi headings are genuinely double width and line up with the ruler.
- DECSLRM re-sent mid-page after a pitch change keeps the margin
  (RM: "use only on a new page").
- DECDEN 2 (LQ) and 3 (NLQ) look different, or the same.
- Slant, strike-through, double underline and overline all print.
- DEC Special Graphics via SS2: box-drawing characters join up at 6 lpi,
  both horizontally and vertically.
- DEC Technical via SS3: arrows, `≤ ≥ ≠ √ ∑ π`, Greek letters.
- Latin-1 text (é ñ ß ©) prints correctly via G1/GR.
- Optional: SGR colour `31`–`36` with a colour ribbon. If it works,
  colour comes into scope later.

**As built (2026-11-28):** `tests/dec-testpage.sh` rather than a
Markdown file, because overline, NLQ, mid-page DECSLRM and the X24E
start need `decpp`. Its last part renders Markdown through
`decppmd --no-init --no-ff`. The checklist with a Result column is in
`docs/dec-commands.md` section 10.

## Risks

- **Margins and pitch changes.** DECSHORP clears margins on every pitch
  change, and the RM discourages mid-page DECSLRM. If the test page
  shows trouble, fall back to implementing the left margin with spaces
  in the renderer (a "soft margin") and never sending DECSLRM.
- **Accidental C1 bytes** would be silent corruption. Guarded by the
  charset whitelist, and by a test asserting that no 0x80–0x9F byte
  appears in rendered Latin-1 text.
- **Mode left behind.** By decision 3 nothing switches back
  automatically. An `ibmppmd` job sent after `decppmd` prints as junk
  until the printer is switched back. Documented in the man pages and
  README.

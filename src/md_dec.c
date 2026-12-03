/*
 * md_dec - DEC PPL2 backend for the Markdown renderer (decppmd),
 * targeting the 80-column DEC LA75 Plus in its native DEC mode.
 *
 * See md_printer.h. All bytes come from dec_codes; "RM" is the PPL2
 * Programming Reference Manual (reference/la75plus/ppl2-manual/).
 * Differences from the X24E backend:
 *   - real italic (slant), strike-through and double-underlined links
 *     (single-underlined inside bold text, see link());
 *   - more pitches: 10, 12, 13.2, 15, 16.5, 17.1 and 18 cpi;
 *   - double width is half the pitch, which scales the glyphs (RM 3.1.1);
 *     there is no double height;
 *   - every pitch change resets the margins (RM 7-46), so the backend
 *     tracks the pitch and re-sends DECSLRM, scaled to the new pitch;
 *   - text is ISO 8859 (GR), and characters it lacks can come from DEC
 *     Special Graphics (G2, SS2) or DEC Technical (G3, SS3);
 *   - --colour, for the colour ribbon (dec_colour: SGR 30-36).
 */

#include "md_printer.h"
#include "dec_codes.h"

#include <string.h>
#include <strings.h>

/* ----- pitch ----- */

/* Pitches named by integer cpi, with the real pitch in hundredths of
 * a cpi and its 8" line length in columns. */
static const struct { int cpi, x100, columns; } PITCHES[] = {
    { 10, 1000,  80 },
    { 12, 1200,  96 },
    { 13, 1320, 105 },
    { 15, 1500, 120 },
    { 16, 1650, 132 },
    { 17, 1710, 136 },
    { 18, 1800, 144 },
};
#define NPITCHES (sizeof PITCHES / sizeof PITCHES[0])

static int pitch_index(int cpi)
{
    for (size_t i = 0; i < NPITCHES; i++)
        if (PITCHES[i].cpi == cpi) return (int)i;
    return -1;
}

static int x100_of(int cpi)
{
    int i = pitch_index(cpi);
    return i < 0 ? 1000 : PITCHES[i].x100;
}

static int columns_at(int cpi)
{
    int i = pitch_index(cpi);
    return i < 0 ? 80 : PITCHES[i].columns;
}

/* Expanded pitch in hundredths: half, except 15 cpi, whose expanded
 * pitch is 8.25 (dec_cpi_expanded). */
static int expanded_x100(int cpi) { return cpi == 15 ? 825 : x100_of(cpi) / 2; }

/* ----- state ----- */

/* Pitch in effect (ignoring double width), double width, and the body
 * settings needed to put things back. */
static int base_cpi   = 10;
static int dw         = 0;
static int body_cpi   = 10;
static int left_cols  = -1;   /* body margins, in body-pitch columns */
static int right_cols = -1;
static int underlined = 0;    /* single underline on (see link) */
static int bolded     = 0;    /* bold on */
static int linking    = 0;    /* inside a link */
static int dbl        = 0;    /* double underline on */

static void setup(const md_body_t *b)
{
    body_cpi   = b->cpi;
    base_cpi   = b->cpi;
    dw         = 0;
    underlined = 0;
    bolded     = 0;
    linking    = 0;
    dbl        = 0;
    left_cols  = b->left_margin;
    right_cols = b->right_margin;
}

/* DECSLRM for the body margins, scaled to the pitch in effect: the same
 * distance from the sheet edge at any pitch. Columns count from 1, so a
 * left margin of n blank columns is column n + 1; 0 keeps the sheet
 * edge (RM 7-50). */
static void send_margins(FILE *out)
{
    if (left_cols < 0 && right_cols < 0) return;
    int now  = dw ? expanded_x100(base_cpi) : x100_of(base_cpi);
    int body = x100_of(body_cpi);
    int l = left_cols  >= 0 ? left_cols  * now / body + 1 : 0;
    int r = right_cols >= 0 ? right_cols * now / body     : 0;
    dec_margins(out, l, r);
}

/* DECSHORP for the current state, then the margins it reset. */
static void send_pitch(FILE *out)
{
    if (dw) dec_cpi_expanded(out, base_cpi);
    else    dec_cpi(out, base_cpi);
    send_margins(out);
}

static void cpi(FILE *out, int n)        { base_cpi = n; send_pitch(out); }
static void double_width(FILE *out, int on) { dw = on; send_pitch(out); }

/* Code is set at 17.1 cpi, or left alone if the body is already that
 * narrow. Off restores the body pitch. */
static void condensed(FILE *out, int on, const md_body_t *b)
{
    int want = on ? (b->cpi < 17 ? 17 : b->cpi) : b->cpi;
    if (want == base_cpi) return;
    base_cpi = want;
    send_pitch(out);
}

/* ----- underline and links ----- */

/* SGR 24 ends single and double underline alike, so a link inside
 * underlined text (an H3) must put the single underline back.
 *
 * Links are double-underlined, except in bold text: on the LA75 Plus,
 * bold and double underline together make the rest of the print line
 * come out about 3 mm lower (tests/dec-baseline-test.sh), so there a
 * link gets a single underline. Bold turning on inside a link changes
 * its double underline to single before the bold starts. */

static void underline(FILE *out, int on) { underlined = on; dec_underline(out, on); }

static void link(FILE *out, int on)
{
    linking = on;
    if (on) {
        dbl = !bolded;
        if (dbl) dec_double_underline(out, 1);
        else     dec_underline(out, 1);
        return;
    }
    dbl = 0;
    dec_underline(out, 0);
    if (underlined) dec_underline(out, 1);
}

static void bold(FILE *out, int on)
{
    if (on && dbl) {                      /* double -> single underline */
        dec_underline(out, 0);
        dec_underline(out, 1);
        dbl = 0;
    }
    bolded = on;
    dec_bold(out, on);
}

/* ----- framing ----- */

static int ascii_name(const char *n)
{
    return strcasecmp(n, "ASCII") == 0 || strcasecmp(n, "US-ASCII") == 0;
}

static int valid_charset(const char *name)
{
    return ascii_name(name) || dec_iso8859_final(name) != NULL;
}

static void prologue(FILE *out, const md_body_t *b)
{
    /* DECSTR leaves X24E emulation and resets the PPL2 state, with a
     * conditional form feed (RM 7-54, 3-11). Then pin everything the
     * renderer relies on rather than trusting set-up. */
    dec_soft_reset(out);
    dec_attrs_off(out);
    dec_lnm(out, 0);                  /* LF only feeds; we send CR LF */
    dec_crnlm(out, 0);
    dec_designate_94(out, 0, "B");    /* ASCII in G0, invoked into GL */
    dec_ls0(out);
    const char *f = dec_iso8859_final(b->charset);
    dec_designate_96(out, 1, f ? f : "A");  /* ISO 8859 in G1 ... */
    dec_ls1r(out);                    /* ... invoked into GR */
    dec_designate_94(out, 2, "0");    /* DEC Special Graphics: SS2 */
    dec_designate_94(out, 3, ">");    /* DEC Technical: SS3 */
    dec_density(out, b->quality);
    send_pitch(out);                  /* DECSHORP, then DECSLRM */
    dec_lpi(out, b->lpi);
}

/* End of job: attributes off. Not DECSTR, whose conditional form feed
 * would eject the page after --no-ff. */
static void reset(FILE *out) { dec_attrs_off(out); }

/* ----- tables ----- */

/* Columns at `c`. An explicit --page-width is taken to be at the body
 * pitch and scaled to the narrower pitches. */
static int width_for(int page_width, int body, int c)
{
    if (page_width > 0) return page_width * x100_of(c) / x100_of(body);
    return columns_at(c);
}

/* Ladder: the body pitch, then each narrower pitch; condensed is never
 * requested. */
static int table_style(int page_width, int body, int table_width, int *cpi_out)
{
    for (size_t i = 0; i < NPITCHES; i++) {
        int c = PITCHES[i].cpi;
        if (c < body) continue;
        if (table_width <= width_for(page_width, body, c)) {
            *cpi_out = c;
            return 0;
        }
    }
    *cpi_out = 18;    /* give up: narrowest pitch, let it overflow */
    return 0;
}

/* ----- characters beyond the ISO 8859 set ----- */

/* Unicode to DEC Special Graphics (RM Figure A-3), printed with SS2.
 * The box-drawing block has its own table, BOX. */
static const struct { long cp; unsigned char b; } SPECIAL[] = {
    { 0x25C6, 0x60 }, { 0x2666, 0x60 },                   /* ◆ ♦ */
    { 0x2592, 0x61 },                                     /* ▒ */
    { 0x2409, 0x62 }, { 0x240C, 0x63 }, { 0x240D, 0x64 }, /* ␉ ␌ ␍ */
    { 0x240A, 0x65 }, { 0x00B0, 0x66 }, { 0x00B1, 0x67 }, /* ␊ ° ± */
    { 0x2424, 0x68 }, { 0x240B, 0x69 },                   /* ␤ ␋ */
    { 0x23BC, 0x72 }, { 0x23BD, 0x73 },                   /* ⎼ ⎽ scan 7, 9 */
    { 0x2264, 0x79 }, { 0x2265, 0x7A }, { 0x03C0, 0x7B }, /* ≤ ≥ π */
    { 0x2260, 0x7C }, { 0x00A3, 0x7D }, { 0x00B7, 0x7E }, /* ≠ £ · */
};

/* Unicode to DEC Technical (RM Figure A-4), printed with SS3. Characters
 * also in Special Graphics are found there first. The component pieces
 * for large symbols (2/1..3/7 bar a few) are left out. */
static const struct { long cp; unsigned char b; } TECHNICAL[] = {
    { 0x23B7, 0x21 }, { 0x2320, 0x24 }, { 0x2321, 0x25 }, /* ⎷ ⌠ ⌡ */
    { 0x23A1, 0x27 }, { 0x23A3, 0x28 }, { 0x23A4, 0x29 }, /* ⎡ ⎣ ⎤ */
    { 0x23A6, 0x2A }, { 0x239B, 0x2B }, { 0x239D, 0x2C }, /* ⎦ ⎛ ⎝ */
    { 0x239E, 0x2D }, { 0x23A0, 0x2E }, { 0x23A8, 0x2F }, /* ⎞ ⎠ ⎨ */
    { 0x23AC, 0x30 },                                     /* ⎬ */
    { 0x222B, 0x3F }, { 0x2234, 0x40 }, { 0x221D, 0x41 }, /* ∫ ∴ ∝ */
    { 0x221E, 0x42 }, { 0x00F7, 0x43 }, { 0x0394, 0x44 }, /* ∞ ÷ Δ */
    { 0x2206, 0x44 }, { 0x2207, 0x45 }, { 0x03A6, 0x46 }, /* ∆ ∇ Φ */
    { 0x0393, 0x47 }, { 0x223C, 0x48 }, { 0x2243, 0x49 }, /* Γ ∼ ≃ */
    { 0x0398, 0x4A }, { 0x00D7, 0x4B }, { 0x039B, 0x4C }, /* Θ × Λ */
    { 0x21D4, 0x4D }, { 0x21D2, 0x4E }, { 0x2261, 0x4F }, /* ⇔ ⇒ ≡ */
    { 0x03A0, 0x50 }, { 0x03A8, 0x51 }, { 0x03A3, 0x53 }, /* Π Ψ Σ */
    { 0x2211, 0x53 }, { 0x221A, 0x56 }, { 0x03A9, 0x57 }, /* ∑ √ Ω */
    { 0x2126, 0x57 }, { 0x039E, 0x58 }, { 0x03A5, 0x59 }, /* Ω Ξ Υ */
    { 0x2282, 0x5A }, { 0x2283, 0x5B }, { 0x2229, 0x5C }, /* ⊂ ⊃ ∩ */
    { 0x222A, 0x5D }, { 0x2227, 0x5E }, { 0x2228, 0x5F }, /* ∪ ∧ ∨ */
    { 0x00AC, 0x60 }, { 0x03B1, 0x61 }, { 0x03B2, 0x62 }, /* ¬ α β */
    { 0x03C7, 0x63 }, { 0x03B4, 0x64 }, { 0x03B5, 0x65 }, /* χ δ ε */
    { 0x03C6, 0x66 }, { 0x03D5, 0x66 }, { 0x03B3, 0x67 }, /* φ ϕ γ */
    { 0x03B7, 0x68 }, { 0x03B9, 0x69 }, { 0x03B8, 0x6A }, /* η ι θ */
    { 0x03BA, 0x6B }, { 0x03BB, 0x6C }, { 0x03BD, 0x6E }, /* κ λ ν */
    { 0x2202, 0x6F }, { 0x03C8, 0x71 }, { 0x03C1, 0x72 }, /* ∂ ψ ρ */
    { 0x03C3, 0x73 }, { 0x03C4, 0x74 }, { 0x0192, 0x76 }, /* σ τ ƒ */
    { 0x03C9, 0x77 }, { 0x03BE, 0x78 }, { 0x03C5, 0x79 }, /* ω ξ υ */
    { 0x03B6, 0x7A }, { 0x2190, 0x7B }, { 0x2191, 0x7C }, /* ζ ← ↑ */
    { 0x2192, 0x7D }, { 0x2193, 0x7E },                   /* → ↓ */
};

/* The box-drawing block, U+2500-257F, as DEC Special Graphics codes.
 * The set has only light solid lines, so heavy, double, dashed and
 * rounded forms, and mixtures of them, map to the light line or join
 * with the same arms; half lines become whole ones. The diagonals have
 * no counterpart ('.' here): see PLAIN. */
#define BOX_FIRST 0x2500
#define BOX_LAST  0x257F
static const char BOX[] =
    "qqxxqqxxqqxxllll"   /* U+2500 */
    "kkkkmmmmjjjjtttt"   /* U+2510 */
    "ttttuuuuuuuuwwww"   /* U+2520 */
    "wwwwvvvvvvvvnnnn"   /* U+2530 */
    "nnnnnnnnnnnnqqxx"   /* U+2540 */
    "qxlllkkkmmmjjjtt"   /* U+2550 */
    "tuuuwwwvvvnnnlkj"   /* U+2560 */
    "m...qxqxqxqxqxqx";  /* U+2570 */

/* Characters printed as an ASCII substitute, where iconv's choice is
 * poor (macOS gives curly apostrophes as ` and an acute accent) or it
 * has none (the diagonals). */
static const struct { long cp; unsigned char b; } PLAIN[] = {
    { 0x2018, '\'' }, { 0x2019, '\'' },                   /* ‘ ’ */
    { 0x201A, ',' },  { 0x2032, '\'' },                   /* ‚ ′ */
    { 0x2571, '/' },  { 0x2572, '\\' }, { 0x2573, 'X' },   /* ╱ ╲ ╳ */
};

static int encode_char(long cp, unsigned char *buf)
{
    for (size_t i = 0; i < sizeof PLAIN / sizeof PLAIN[0]; i++)
        if (PLAIN[i].cp == cp) {
            buf[0] = PLAIN[i].b;
            return 1;
        }
    if (cp >= BOX_FIRST && cp <= BOX_LAST && BOX[cp - BOX_FIRST] != '.') {
        buf[0] = 0x1B; buf[1] = 'N';                          /* SS2 */
        buf[2] = (unsigned char)BOX[cp - BOX_FIRST];
        return 3;
    }
    for (size_t i = 0; i < sizeof SPECIAL / sizeof SPECIAL[0]; i++)
        if (SPECIAL[i].cp == cp) {
            buf[0] = 0x1B; buf[1] = 'N'; buf[2] = SPECIAL[i].b;   /* SS2 */
            return 3;
        }
    for (size_t i = 0; i < sizeof TECHNICAL / sizeof TECHNICAL[0]; i++)
        if (TECHNICAL[i].cp == cp) {
            buf[0] = 0x1B; buf[1] = 'O'; buf[2] = TECHNICAL[i].b; /* SS3 */
            return 3;
        }
    return 0;
}

/* ----- the backend ----- */

static int valid_cpi(int c) { return dec_cpi_valid(c); }
static void quality(FILE *out, int q) { dec_density(out, q); }

const md_printer_t md_printer = {
    .prog_name         = "decppmd",
    .version           = "1.0.0",
    .summary           = "a DEC PPL2 byte stream",
    .cpi_help          = "10|12|13|15|16|17|18 (13 = 13.2, 16 = 16.5, 17 = 17.1)",
    .cpi_list          = "10, 12, 13, 15, 16, 17 or 18",
    .quality_help      = "draft|lq|nlq",
    .default_charset   = "ISO-8859-1",
    .example_printer   = "la75",
    .newline           = "\r\n",
    .default_cpi       = 10,
    .default_font      = 0,
    .default_quality   = DEC_QUALITY_LQ,
    .draft_quality     = DEC_QUALITY_DRAFT,
    .max_lpi           = 12,
    .code_font         = -1,
    .wrap_by_default   = 1,

    .valid_cpi         = valid_cpi,
    .font_from_name    = NULL,
    .quality_from_name = dec_quality_from_name,
    .valid_lpi         = dec_lpi_valid,
    .lpi_list          = "2, 3, 4, 6, 8 or 12",
    .valid_charset     = valid_charset,

    .setup             = setup,
    .prologue          = prologue,
    .reset             = reset,
    .ff                = dec_ff,

    .bold              = bold,
    .italic            = dec_italic,
    .underline         = underline,
    .double_width      = double_width,
    .double_height     = NULL,
    .font              = NULL,
    .quality           = quality,
    .cpi               = cpi,
    .condensed         = condensed,
    .strike            = dec_strike,
    .link              = link,
    .colour            = dec_colour,

    .encode_char       = encode_char,

    .columns_at        = columns_at,
    .table_style       = table_style,
};

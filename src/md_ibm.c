/*
 * md_ibm - IBM Proprinter X24E backend for the Markdown renderer
 * (ibmppmd), targeting the 80-column DEC LA75 Plus.
 *
 * See md_printer.h. All bytes come from ibm_codes; table references are
 * to Appendix D of the LA75 Plus manual. Differences from the Epson
 * backend:
 *   - lines end in CR LF;
 *   - no italic (the renderer underlines instead) and no fonts;
 *   - pitches are 10, 12 and 17 cpi (17 = SI condensed), 80 columns at
 *     10 cpi;
 *   - code blocks switch quality with ESC H / ESC G (NLQ off/on).
 */

#include "md_printer.h"
#include "ibm_codes.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static int valid_cpi(int cpi) { return cpi == 10 || cpi == 12 || cpi == 17; }

/* 8" printable width. */
static int columns_at(int cpi)
{
    if (cpi == 12) return 96;
    if (cpi == 17) return 136;
    return 80;
}

/* "CP850", "IBM850", "ibm-850" -> 850; anything else -> -1. */
static int code_page_of(const char *charset)
{
    if (!charset) return -1;
    const char *p = charset;
    if (strncmp(p, "CP", 2) == 0 || strncmp(p, "cp", 2) == 0)        p += 2;
    else if (strncmp(p, "IBM", 3) == 0 || strncmp(p, "ibm", 3) == 0) p += 3;
    else return -1;
    if (*p == '-') p++;
    if (!isdigit((unsigned char)*p)) return -1;
    char *end;
    long cp = strtol(p, &end, 10);
    return (*end == '\0') ? (int)cp : -1;
}

static void prologue(FILE *out, const md_body_t *b)
{
    /* ESC @ restores the *set-up* defaults, which may include
     * Emphasized, double height or auto-LF (LA75 set-up X24 2/6/7), so
     * pin everything the renderer relies on. */
    ibm_init(out);
    ibm_auto_lf(out, 0);              /* we send CR LF ourselves */
    ibm_bold(out, 0);
    ibm_char_size(out, 0, 1, 1);      /* single height and width */
    ibm_print_mode(out, b->quality, b->cpi);
    ibm_lpi(out, b->lpi);

    /* Keep the printer's code page in step with --charset when it is
     * one the printer knows; otherwise leave the set-up choice alone. */
    int cp = code_page_of(b->charset);
    if (cp > 0) ibm_code_page(out, cp);

    /* ESC X sets both margins; fill in whichever was not given. */
    if (b->left_margin >= 0 || b->right_margin >= 0) {
        int left  = b->left_margin  >= 0 ? b->left_margin  : 0;
        int right = b->right_margin >= 0 ? b->right_margin : columns_at(b->cpi);
        ibm_margins(out, left, right);
    }
}

static void quality(FILE *out, int q) { ibm_nlq(out, q == IBM_QUALITY_LQ); }
static void cpi(FILE *out, int n)     { ibm_cpi(out, n); }

static void condensed(FILE *out, int on, const md_body_t *b)
{
    if (on) {
        /* SI is ignored at 12 cpi (Table D-6), so drop to pica first. */
        if (b->cpi == 12) ibm_pica(out);
        ibm_condensed(out);
    } else {
        /* DC2 cancels SI but resets to 10 cpi: restore the body pitch. */
        ibm_pica(out);
        if (b->cpi != 10) ibm_cpi(out, b->cpi);
    }
}

/* Columns at `cpi`. An explicit --page-width is taken to be at the body
 * pitch and scaled to the narrower pitches. */
static int width_for(int page_width, int body_cpi, int cpi)
{
    if (page_width > 0) return page_width * cpi / body_cpi;
    return columns_at(cpi);
}

/* Ladder: body pitch, then each narrower pitch of 12 and 17 cpi.
 * 17 cpi is selected as a pitch (SI) rather than via the condensed flag,
 * so condensed is never requested. */
static int table_style(int page_width, int body_cpi, int table_width, int *cpi_out)
{
    static const int ladder[] = { 10, 12, 17 };
    for (size_t i = 0; i < sizeof ladder / sizeof ladder[0]; i++) {
        int c = ladder[i];
        if (c < body_cpi) continue;
        if (table_width <= width_for(page_width, body_cpi, c)) {
            *cpi_out = c;
            return 0;
        }
    }
    /* Give up: 17 cpi and let it overflow. */
    *cpi_out = 17;
    return 0;
}

const md_printer_t md_printer = {
    .prog_name         = "ibmppmd",
    .version           = "1.0.0",
    .summary           = "an IBM Proprinter X24E byte stream",
    .cpi_help          = "10|12|17",
    .cpi_list          = "10, 12 or 17",
    .default_charset   = "CP437",
    .example_printer   = "la75",
    .newline           = "\r\n",
    .default_cpi       = 10,
    .default_font      = 0,
    .default_quality   = IBM_QUALITY_LQ,
    .draft_quality     = IBM_QUALITY_DRAFT,
    .max_lpi           = 72,
    .code_font         = -1,
    .wrap_by_default   = 1,

    .valid_cpi         = valid_cpi,
    .font_from_name    = NULL,
    .quality_from_name = ibm_quality_from_name,

    .prologue          = prologue,
    .reset             = ibm_init,
    .ff                = ibm_ff,

    .bold              = ibm_bold,
    .italic            = NULL,
    .underline         = ibm_underline,
    .double_width      = ibm_double_width,
    .double_height     = ibm_double_height,
    .font              = NULL,
    .quality           = quality,
    .cpi               = cpi,
    .condensed         = condensed,

    .columns_at        = columns_at,
    .table_style       = table_style,
};

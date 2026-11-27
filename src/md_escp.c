/*
 * md_escp - Epson ESC/P 2 backend for the Markdown renderer (escpmd).
 *
 * See md_printer.h. All bytes come from escp_codes.
 */

#include "md_printer.h"
#include "escp_codes.h"

static int valid_cpi(int cpi) { return cpi == 10 || cpi == 12 || cpi == 15; }

static void prologue(FILE *out, const md_body_t *b)
{
    escp_init(out);
    escp_quality(out, b->quality);
    escp_cpi(out, b->cpi);
    escp_font(out, b->font);
    escp_lpi(out, b->lpi);
    if (b->left_margin  >= 0) escp_left_margin(out, b->left_margin);
    if (b->right_margin >= 0) escp_right_margin(out, b->right_margin);
}

static void condensed(FILE *out, int on, const md_body_t *b)
{
    (void)b;   /* DC2 cancels SI without touching the base pitch */
    if (on) escp_condensed(out);
    else    escp_cancel_condensed(out);
}

/* Wide-carriage defaults (~13.2" printable width). */
static int columns_at(int cpi)
{
    if (cpi == 10) return 132;
    if (cpi == 12) return 158;
    if (cpi == 15) return 198;
    return 132;  /* fallback */
}

static int width_for(int page_width, int cpi)
{
    /* An explicit page width is used as-is (assumes it matches the CPI). */
    return page_width > 0 ? page_width : columns_at(cpi);
}

/* Ladder: body pitch, then body + condensed, then 12 and 15 cpi each
 * with and without condensed (condensed is treated as ~2x). */
static int table_style(int page_width, int cpi, int table_width, int *cpi_out)
{
    int avail = width_for(page_width, cpi);
    if (table_width <= avail)     { *cpi_out = cpi; return 0; }
    if (table_width <= avail * 2) { *cpi_out = cpi; return 1; }

    if (cpi != 12) {
        avail = width_for(page_width, 12);
        if (table_width <= avail)     { *cpi_out = 12; return 0; }
        if (table_width <= avail * 2) { *cpi_out = 12; return 1; }
    }
    if (cpi != 15) {
        avail = width_for(page_width, 15);
        if (table_width <= avail)     { *cpi_out = 15; return 0; }
        if (table_width <= avail * 2) { *cpi_out = 15; return 1; }
    }

    /* Give up: use 15 CPI + condensed and let it overflow. */
    *cpi_out = 15;
    return 1;
}

const md_printer_t md_printer = {
    .prog_name         = "escpmd",
    .version           = "1.1.0",
    .summary           = "an ESC/P 2 byte stream",
    .cpi_help          = "10|12|15",
    .cpi_list          = "10, 12 or 15",
    .default_charset   = "ISO-8859-1",
    .example_printer   = "pp404",
    .newline           = "\n",
    .default_cpi       = 10,
    .default_font      = ESCP_FONT_ROMAN,
    .default_quality   = ESCP_QUALITY_LQ,
    .draft_quality     = ESCP_QUALITY_DRAFT,
    .max_lpi           = 360,
    .code_font         = ESCP_FONT_COURIER,

    .valid_cpi         = valid_cpi,
    .font_from_name    = escp_font_from_name,
    .quality_from_name = escp_quality_from_name,

    .prologue          = prologue,
    .reset             = escp_init,
    .ff                = escp_ff,

    .bold              = escp_bold,
    .italic            = escp_italic,
    .underline         = escp_underline,
    .double_width      = escp_double_width,
    .double_height     = escp_double_height,
    .font              = escp_font,
    .quality           = escp_quality,
    .cpi               = escp_cpi,
    .condensed         = condensed,

    .columns_at        = columns_at,
    .table_style       = table_style,
};

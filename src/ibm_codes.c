/*
 * ibm_codes - IBM Proprinter X24E byte emitters.
 *
 * See ibm_codes.h for the public API. Table references are to Appendix D
 * of the DEC LA75 Plus manual.
 */

#define _POSIX_C_SOURCE 200809L

#include "ibm_codes.h"
#include "escp_codes.h"

#include <string.h>

#define ESC 0x1B

/* ----- control characters (Table D-2) ----- */

void ibm_bell(FILE *out)                     { escp_emit1(out, 0x07); }
void ibm_bs(FILE *out)                       { escp_emit1(out, 0x08); }
void ibm_ht(FILE *out)                       { escp_emit1(out, 0x09); }
void ibm_lf(FILE *out)                       { escp_emit1(out, 0x0A); }
void ibm_vt(FILE *out)                       { escp_emit1(out, 0x0B); }
void ibm_ff(FILE *out)                       { escp_emit1(out, 0x0C); }
void ibm_cr(FILE *out)                       { escp_emit1(out, 0x0D); }
void ibm_double_width_line(FILE *out)        { escp_emit1(out, 0x0E); }
void ibm_cancel_double_width_line(FILE *out) { escp_emit1(out, 0x14); }
void ibm_condensed(FILE *out)                { escp_emit1(out, 0x0F); }
void ibm_select(FILE *out)                   { escp_emit1(out, 0x11); }
void ibm_deselect(FILE *out)                 { escp_emit1(out, 0x13); }
void ibm_cancel(FILE *out)                   { escp_emit1(out, 0x18); }

/* ----- terminal management (Table D-3) ----- */

void ibm_init(FILE *out) { escp_emit2(out, ESC, '@'); }

int ibm_code_page(FILE *out, int cp)
{
    /* Code pages listed for ESC [ T in Table D-3 (852/866 need the
     * optional cartridge). */
    static const int known[] = { 437, 190, 210, 220, 850, 852, 857,
                                 860, 863, 865, 866 };
    size_t i;
    for (i = 0; i < sizeof known / sizeof known[0]; i++)
        if (known[i] == cp) break;
    if (i == sizeof known / sizeof known[0]) return -1;

    /* Code-page number is most-significant byte first. */
    unsigned char buf[9] = { ESC, '[', 'T', 0x04, 0x00, 0x00, 0x00,
                             (unsigned char)((cp >> 8) & 0xFF),
                             (unsigned char)(cp & 0xFF) };
    escp_emit(out, buf, sizeof buf);
    return 0;
}

/* ----- pitch and quality (Tables D-2, D-5) ----- */

void ibm_pica(FILE *out)  { escp_emit1(out, 0x12); }
void ibm_elite(FILE *out) { escp_emit2(out, ESC, ':'); }

int ibm_cpi(FILE *out, int cpi)
{
    switch (cpi) {
        case 10: ibm_pica(out);      return 0;
        case 12: ibm_elite(out);     return 0;
        case 17: ibm_condensed(out); return 0;
        default: return -1;
    }
}

void ibm_proportional(FILE *out, int on) { escp_emit3(out, ESC, 'P', on ? 1 : 0); }
void ibm_nlq(FILE *out, int on)          { escp_emit2(out, ESC, on ? 'G' : 'H'); }

int ibm_print_mode(FILE *out, int quality, int cpi)
{
    /* ESC I bit layout: bit 1 = LQ, bit 3 = 12 cpi, bit 4 = 17 cpi. */
    unsigned char n;
    switch (cpi) {
        case 10: n = 0x00; break;
        case 12: n = 0x08; break;
        case 17: n = 0x10; break;
        default: return -1;
    }
    if (quality == IBM_QUALITY_LQ) n |= 0x02;
    escp_emit3(out, ESC, 'I', n);
    return 0;
}

void ibm_print_mode_proportional(FILE *out) { escp_emit3(out, ESC, 'I', 0x03); }

/* ----- style (Table D-5) ----- */

void ibm_bold(FILE *out, int on)         { escp_emit2(out, ESC, on ? 'E' : 'F'); }
void ibm_underline(FILE *out, int on)    { escp_emit3(out, ESC, '-', on ? 1 : 0); }
void ibm_overline(FILE *out, int on)     { escp_emit3(out, ESC, '_', on ? 1 : 0); }
void ibm_double_width(FILE *out, int on) { escp_emit3(out, ESC, 'W', on ? 1 : 0); }

void ibm_char_size(FILE *out, int spacing, int height, int width)
{
    /* P1/P2 layout is not given in Appendix D; taken from the PP-404
     * manual Appendix E (ESC [ @ example 1B 5B 40 04 00 00 00 22 02). */
    unsigned char buf[9] = { ESC, '[', '@', 0x04, 0x00, 0x00, 0x00,
                             (unsigned char)(((spacing & 0x0F) << 4) | (height & 0x0F)),
                             (unsigned char)(width & 0x0F) };
    escp_emit(out, buf, sizeof buf);
}

void ibm_double_height(FILE *out, int on) { ibm_char_size(out, 0, on ? 2 : 1, 0); }

void ibm_script(FILE *out, int s)
{
    if (s == IBM_SCRIPT_NONE) escp_emit2(out, ESC, 'T');
    else                      escp_emit3(out, ESC, 'S', s == IBM_SCRIPT_SUB ? 1 : 0);
}

void ibm_color(FILE *out, int c) { escp_emit3(out, ESC, 'r', (unsigned char)c); }

/* ----- vertical form handling (Tables D-4, D-7) ----- */

void ibm_line_spacing_1_8(FILE *out)  { escp_emit2(out, ESC, '0'); }
void ibm_line_spacing_7_72(FILE *out) { escp_emit2(out, ESC, '1'); }

void ibm_line_spacing_72(FILE *out, int n)
{
    unsigned char buf[5] = { ESC, 'A', (unsigned char)n, ESC, '2' };
    escp_emit(out, buf, sizeof buf);
}

void ibm_line_spacing_216(FILE *out, int n) { escp_emit3(out, ESC, '3', (unsigned char)n); }
void ibm_feed_216(FILE *out, int n)         { escp_emit3(out, ESC, 'J', (unsigned char)n); }

void ibm_lpi(FILE *out, int n)
{
    if (n == 8) ibm_line_spacing_1_8(out);
    else        ibm_line_spacing_72(out, 72 / n);
}

void ibm_top_of_form(FILE *out)          { escp_emit2(out, ESC, '4'); }
void ibm_auto_lf(FILE *out, int on)      { escp_emit3(out, ESC, '5', on ? 1 : 0); }
void ibm_page_lines(FILE *out, int n)    { escp_emit3(out, ESC, 'C', (unsigned char)n); }

void ibm_page_inches(FILE *out, int n)
{
    unsigned char buf[4] = { ESC, 'C', 0x00, (unsigned char)n };
    escp_emit(out, buf, sizeof buf);
}

void ibm_skip_perf(FILE *out, int n) { escp_emit3(out, ESC, 'N', (unsigned char)n); }
void ibm_no_skip_perf(FILE *out)     { escp_emit2(out, ESC, 'O'); }

/* ----- horizontal form handling (Table D-5) ----- */

void ibm_margins(FILE *out, int left, int right)
{
    unsigned char buf[4] = { ESC, 'X', (unsigned char)left, (unsigned char)right };
    escp_emit(out, buf, sizeof buf);
}

void ibm_h_rel(FILE *out, int n)          { escp_emit_word(out, 'd', n); }
void ibm_clear_htabs(FILE *out)           { escp_emit3(out, ESC, 'D', 0x00); }
void ibm_clear_vtabs(FILE *out)           { escp_emit3(out, ESC, 'B', 0x00); }
void ibm_default_htabs(FILE *out)         { escp_emit2(out, ESC, 'R'); }
void ibm_unidirectional(FILE *out, int on){ escp_emit3(out, ESC, 'U', on ? 1 : 0); }

/* ----- character set (Table D-9) ----- */

void ibm_char_set_1(FILE *out) { escp_emit2(out, ESC, '7'); }
void ibm_char_set_2(FILE *out) { escp_emit2(out, ESC, '6'); }

/* ----- text with CR/LF line endings ----- */

void ibm_textn_crlf(FILE *out, const char *s, size_t n, int *last)
{
    size_t start = 0;
    for (size_t i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == '\n' && *last != '\r') {
            escp_emit(out, (const unsigned char *)s + start, i - start);
            escp_emit1(out, '\r');
            start = i;
        }
        *last = c;
    }
    escp_emit(out, (const unsigned char *)s + start, n - start);
}

/* ----- string mappers ----- */

int ibm_quality_from_name(const char *name)
{
    if (strcmp(name, "draft") == 0) return IBM_QUALITY_DRAFT;
    if (strcmp(name, "lq")    == 0) return IBM_QUALITY_LQ;
    return -1;
}

int ibm_script_from_name(const char *name)
{
    if (strcmp(name, "super") == 0) return IBM_SCRIPT_SUPER;
    if (strcmp(name, "sub")   == 0) return IBM_SCRIPT_SUB;
    if (strcmp(name, "none")  == 0) return IBM_SCRIPT_NONE;
    return -1;
}

int ibm_color_from_name(const char *name)
{
    static const char *names[] = { "black", "magenta", "cyan", "blue",
                                   "yellow", "red", "green" };
    for (int i = 0; i < (int)(sizeof names / sizeof names[0]); i++)
        if (strcmp(name, names[i]) == 0) return i;
    return -1;
}

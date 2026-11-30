/*
 * dec_codes - DEC PPL2 byte emitters.
 *
 * See dec_codes.h for the public API and the citation scheme
 * ("C-n" = LA75 Plus manual Appendix C table, "RM n-n" = PPL2
 * Programming Reference Manual page).
 */

#define _POSIX_C_SOURCE 200809L

#include "dec_codes.h"
#include "dm_io.h"

#include <ctype.h>
#include <string.h>

#define ESC 0x1B

/* ESC [ <params> <final>. params may be NULL or "" for none. */
static void csi(FILE *out, const char *params, unsigned char final)
{
    dm_emit2(out, ESC, '[');
    if (params && *params) dm_emit(out, (const unsigned char *)params, strlen(params));
    dm_emit1(out, final);
}

/* ESC [ <n> <final>, n in decimal (RM 2.5.2: no leading zeros needed). */
static void csi_n(FILE *out, int n, unsigned char final)
{
    char buf[16];
    snprintf(buf, sizeof buf, "%d", n);
    csi(out, buf, final);
}

/* ESC [ <n> <i> <final>: one parameter then an intermediate byte. */
static void csi_n_i(FILE *out, int n, unsigned char inter, unsigned char final)
{
    char buf[16];
    snprintf(buf, sizeof buf, "%d%c", n, inter);
    csi(out, buf, final);
}

/* ESC [ ? <n> h|l: DEC private mode set/reset. */
static void dec_mode(FILE *out, int n, int on)
{
    char buf[16];
    snprintf(buf, sizeof buf, "?%d", n);
    csi(out, buf, on ? 'h' : 'l');
}

/* ----- C0 controls ----- */

void dec_bell(FILE *out) { dm_emit1(out, 0x07); }
void dec_bs(FILE *out)   { dm_emit1(out, 0x08); }
void dec_ht(FILE *out)   { dm_emit1(out, 0x09); }
void dec_lf(FILE *out)   { dm_emit1(out, 0x0A); }
void dec_vt(FILE *out)   { dm_emit1(out, 0x0B); }
void dec_ff(FILE *out)   { dm_emit1(out, 0x0C); }
void dec_cr(FILE *out)   { dm_emit1(out, 0x0D); }

/* ----- reset and protocol ----- */

/* Must be exactly ESC [ ! p to be recognised in X24E mode (RM 7-82). */
void dec_soft_reset(FILE *out) { csi(out, "!", 'p'); }
void dec_ris(FILE *out)        { dm_emit2(out, ESC, 'c'); }
void dec_rocs(FILE *out)       { dm_emit3(out, ESC, '%', '@'); }
void dec_socs(FILE *out)       { dm_emit3(out, ESC, '%', '='); }

/* ----- modes ----- */

void dec_lnm(FILE *out, int on)            { csi(out, "20", on ? 'h' : 'l'); }
void dec_crnlm(FILE *out, int on)          { dec_mode(out, 40, on); }
void dec_autowrap(FILE *out, int on)       { dec_mode(out, 7, on); }
void dec_unidirectional(FILE *out, int on) { dec_mode(out, 41, on); }

/* ----- horizontal pitch ----- */

void dec_pitch(FILE *out, int ps) { csi_n(out, ps, 'w'); }

/* DECSHORP parameters (RM 7-45) for each normal pitch and its expanded
 * (half) pitch. */
static const struct { int cpi, ps, expanded_ps; } pitches[] = {
    { 10,  1,  5 },     /* 10   -> 5    */
    { 12,  2,  6 },     /* 12   -> 6    */
    { 13,  3,  7 },     /* 13.2 -> 6.6  */
    { 15,  9,  8 },     /* 15   -> 8.25 (7.5 does not exist) */
    { 16,  4,  8 },     /* 16.5 -> 8.25 */
    { 17, 11, 12 },     /* 17.1 -> 8.55 */
    { 18, 13, 14 },     /* 18   -> 9    */
};

static int pitch_index(int cpi)
{
    for (int i = 0; i < (int)(sizeof pitches / sizeof pitches[0]); i++)
        if (pitches[i].cpi == cpi) return i;
    return -1;
}

int dec_cpi_valid(int cpi) { return pitch_index(cpi) >= 0; }

int dec_cpi(FILE *out, int cpi)
{
    int i = pitch_index(cpi);
    if (i < 0) return -1;
    dec_pitch(out, pitches[i].ps);
    return 0;
}

int dec_cpi_expanded(FILE *out, int cpi)
{
    int i = pitch_index(cpi);
    if (i < 0) return -1;
    dec_pitch(out, pitches[i].expanded_ps);
    return 0;
}

/* ----- quality ----- */

void dec_density(FILE *out, int quality)
{
    /* DECDEN: 1 draft, 2 letter quality, 3 near letter quality. */
    csi_n_i(out, quality + 1, '"', 'z');
}

/* ----- vertical pitch ----- */

static int lpi_ps(int lpi)
{
    switch (lpi) {
        case 6:  return 1;
        case 8:  return 2;
        case 12: return 3;
        case 2:  return 4;
        case 3:  return 5;
        case 4:  return 6;
        default: return -1;
    }
}

int dec_lpi_valid(int lpi) { return lpi_ps(lpi) > 0; }

int dec_lpi(FILE *out, int lpi)
{
    int ps = lpi_ps(lpi);
    if (ps < 0) return -1;
    csi_n(out, ps, 'z');
    return 0;
}

/* ----- page ----- */

void dec_margins(FILE *out, int left, int right)
{
    char buf[32];
    snprintf(buf, sizeof buf, "%d;%d", left, right);
    csi(out, buf, 's');
}

void dec_page_lines(FILE *out, int n) { csi_n(out, n, 't'); }

/* ----- graphic rendition ----- */

static void sgr(FILE *out, int n) { csi_n(out, n, 'm'); }

void dec_attrs_off(FILE *out)                { sgr(out, 0); }
void dec_bold(FILE *out, int on)             { sgr(out, on ? 1 : 22); }
void dec_italic(FILE *out, int on)           { sgr(out, on ? 3 : 23); }
void dec_underline(FILE *out, int on)        { sgr(out, on ? 4 : 24); }
void dec_double_underline(FILE *out, int on) { sgr(out, on ? 21 : 24); }
void dec_strike(FILE *out, int on)           { sgr(out, on ? 9 : 29); }
void dec_overline(FILE *out, int on)         { sgr(out, on ? 53 : 55); }
void dec_colour(FILE *out, int c)            { sgr(out, 30 + (c >= 0 && c <= 6 ? c : 0)); }

void dec_script(FILE *out, int s)
{
    /* Private parameters: never mixed with standard ones (RM 7-78). */
    const char *p = s == DEC_SCRIPT_SUPER ? "?4" : s == DEC_SCRIPT_SUB ? "?5" : "?24";
    csi(out, p, 'm');
}

/* ----- character sets ----- */

/* A Table C-11 final: one character in 3/0..7/14, optionally preceded
 * by one intermediate in 2/0..2/15 (e.g. "%5"). */
static int valid_final(const char *f)
{
    size_t n = f ? strlen(f) : 0;
    if (n == 1) return f[0] >= 0x30 && f[0] <= 0x7E;
    if (n == 2) return f[0] >= 0x20 && f[0] <= 0x2F && f[1] >= 0x30 && f[1] <= 0x7E;
    return 0;
}

static void scs(FILE *out, unsigned char i1, const char *final)
{
    dm_emit2(out, ESC, i1);
    dm_emit(out, (const unsigned char *)final, strlen(final));
}

int dec_designate_94(FILE *out, int g, const char *final)
{
    static const unsigned char i1[] = { '(', ')', '*', '+' };
    if (g < 0 || g > 3 || !valid_final(final)) return -1;
    scs(out, i1[g], final);
    return 0;
}

int dec_designate_96(FILE *out, int g, const char *final)
{
    static const unsigned char i1[] = { 0, '-', '.', '/' };
    if (g < 1 || g > 3 || !valid_final(final)) return -1;
    scs(out, i1[g], final);
    return 0;
}

void dec_ls0(FILE *out)  { dm_emit1(out, 0x0F); }
void dec_ls1(FILE *out)  { dm_emit1(out, 0x0E); }
void dec_ls1r(FILE *out) { dm_emit2(out, ESC, '~'); }
void dec_ss2(FILE *out)  { dm_emit2(out, ESC, 'N'); }
void dec_ss3(FILE *out)  { dm_emit2(out, ESC, 'O'); }

const char *dec_iso8859_final(const char *charset)
{
    /* Normalise: upper case, drop '-', '_', ' ', and any ":year" tail. */
    char n[32];
    size_t k = 0;
    for (const char *p = charset; p && *p && *p != ':' && k < sizeof n - 1; p++)
        if (*p != '-' && *p != '_' && *p != ' ')
            n[k++] = (char)toupper((unsigned char)*p);
    n[k] = '\0';

    static const struct { const char *name, *final; } map[] = {
        { "ISO88591", "A" }, { "LATIN1",   "A" }, { "L1", "A" },
        { "ISO88592", "B" }, { "LATIN2",   "B" }, { "L2", "B" },
        { "ISO88595", "L" }, { "CYRILLIC", "L" },
        { "ISO88597", "F" }, { "GREEK",    "F" },
        { "ISO88598", "H" }, { "HEBREW",   "H" },
        { "ISO88599", "M" }, { "LATIN5",   "M" }, { "L5", "M" },
    };
    for (size_t i = 0; i < sizeof map / sizeof map[0]; i++)
        if (strcmp(n, map[i].name) == 0) return map[i].final;
    return NULL;
}

/* ----- string mappers ----- */

int dec_quality_from_name(const char *name)
{
    if (strcmp(name, "draft") == 0) return DEC_QUALITY_DRAFT;
    if (strcmp(name, "lq")    == 0) return DEC_QUALITY_LQ;
    if (strcmp(name, "nlq")   == 0) return DEC_QUALITY_NLQ;
    return -1;
}

int dec_script_from_name(const char *name)
{
    if (strcmp(name, "super") == 0) return DEC_SCRIPT_SUPER;
    if (strcmp(name, "sub")   == 0) return DEC_SCRIPT_SUB;
    if (strcmp(name, "none")  == 0) return DEC_SCRIPT_NONE;
    return -1;
}

int dec_colour_from_name(const char *name)
{
    static const char *const names[] = {
        "black", "red", "green", "yellow", "blue", "magenta", "cyan"
    };
    for (int i = 0; i < (int)(sizeof names / sizeof names[0]); i++)
        if (strcmp(name, names[i]) == 0) return i;
    return -1;
}

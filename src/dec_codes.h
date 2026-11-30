/*
 * dec_codes - DEC PPL2 (ANSI-compliant printing protocol, level 2)
 * byte emitters.
 *
 * Counterpart to escp_codes and ibm_codes for the DEC LA75 Plus in its
 * native DEC mode. Each command is one the LA75 Plus lists in Appendix C
 * of its manual (reference/la75plus/LA75EUG1.pdf); its behaviour is
 * taken from the DEC PPL2 Programming Reference Manual
 * (reference/la75plus/PPLV2PMB.PDF, "RM" below). Both are cited on each
 * function as "C-n" (Appendix C table) and "RM n-n" (page).
 *
 * Every control is sent in its 7-bit form (ESC [ for CSI), so output
 * never depends on the printer's C1 handling (RM 7-15, 7-56). SI and SO
 * are the LS0/LS1 character-set shifts in PPL2, not pitch or width
 * controls.
 *
 * Byte output and write-error handling reuse the dm_emit* primitives.
 */

#ifndef DEC_CODES_H
#define DEC_CODES_H

#include <stdio.h>

/* ----- C0 controls (RM chapter 6) ----- */
void dec_bell(FILE *out);                         /* BEL */
void dec_bs(FILE *out);                           /* BS  */
void dec_ht(FILE *out);                           /* HT  */
void dec_lf(FILE *out);                           /* LF  */
void dec_vt(FILE *out);                           /* VT  */
void dec_ff(FILE *out);                           /* FF  */
void dec_cr(FILE *out);                           /* CR  */

/* ----- reset and protocol (C-10) ----- */
/* DECSTR, ESC [ ! p: soft reset; also returns to DEC PPL2 from X24E
 * emulation. Performs a conditional form feed (RM 7-54, 3-11). */
void dec_soft_reset(FILE *out);
void dec_ris(FILE *out);                          /* RIS, ESC c (RM 7-71) */
void dec_rocs(FILE *out);                         /* ROCS, ESC % @: to DEC (RM 7-72) */
void dec_socs(FILE *out);                         /* SOCS, ESC % =: to X24E (RM 7-82) */

/* ----- modes (C-4, C-10) ----- */
void dec_lnm(FILE *out, int on);                  /* LNM, CSI 20 h/l: LF = new line (RM 7-68) */
void dec_crnlm(FILE *out, int on);                /* DECCRNLM, CSI ? 40 h/l: CR = new line (RM 7-24) */
void dec_autowrap(FILE *out, int on);             /* DECAWM, CSI ? 7 h/l (RM 7-19) */
void dec_unidirectional(FILE *out, int on);       /* DECUPM, CSI ? 41 h/l (RM 7-57) */

/* ----- horizontal pitch, DECSHORP CSI Ps w (C-4, RM 7-45) ----- */
/* Raw DECSHORP parameter: 0..15 (see RM 7-45 for the pitch of each). */
void dec_pitch(FILE *out, int ps);
/* Normal pitches, named by integer cpi: 10, 12, 13 (13.2), 15,
 * 16 (16.5, 132 columns), 17 (17.1) and 18. Returns -1 (and emits
 * nothing) for any other value. */
int  dec_cpi(FILE *out, int cpi);
/* Expanded (double-width) pitch for a normal pitch: half of it, which
 * scales the glyphs to double width (RM 3-1). 10->5, 12->6, 13->6.6,
 * 16->8.25, 17->8.55, 18->9. 15 has no half (7.5 cpi does not exist);
 * it maps to 8.25, the nearest narrower pitch. Returns -1 for other
 * values. */
int  dec_cpi_expanded(FILE *out, int cpi);
int  dec_cpi_valid(int cpi);                      /* 1 if dec_cpi accepts it */

/* ----- quality, DECDEN CSI Ps " z (C-10, RM 7-25) ----- */
typedef enum {
    DEC_QUALITY_DRAFT = 0,                        /* Ps 1 */
    DEC_QUALITY_LQ    = 1,                        /* Ps 2 */
    DEC_QUALITY_NLQ   = 2                         /* Ps 3 */
} dec_quality_t;
void dec_density(FILE *out, int quality);

/* ----- vertical pitch, DECVERP CSI Ps z (C-4, RM 7-58) ----- */
/* 2, 3, 4, 6, 8 or 12 lines per inch. Returns -1 for other values. */
int  dec_lpi(FILE *out, int lpi);
int  dec_lpi_valid(int lpi);

/* ----- page (C-3) ----- */
/* DECSLRM, CSI l ; r s: margins in columns at the current pitch,
 * counted from 1; 0 leaves a margin unchanged (RM 7-50). DECSHORP
 * resets both margins, so re-send after a pitch change (RM 7-46). */
void dec_margins(FILE *out, int left, int right);
void dec_page_lines(FILE *out, int n);            /* DECSLPP, CSI n t (RM 7-48) */

/* ----- graphic rendition, SGR CSI Ps m (C-5, RM 7-77) ----- */
void dec_attrs_off(FILE *out);                    /* SGR 0 */
void dec_bold(FILE *out, int on);                 /* SGR 1 / 22 */
void dec_italic(FILE *out, int on);               /* SGR 3 / 23 (slant) */
void dec_underline(FILE *out, int on);            /* SGR 4 / 24 */
void dec_double_underline(FILE *out, int on);     /* SGR 21 / 24 */
void dec_strike(FILE *out, int on);               /* SGR 9 / 29 */
void dec_overline(FILE *out, int on);             /* SGR 53 / 55 */

typedef enum {
    DEC_SCRIPT_SUPER = 0,                         /* SGR ?4  */
    DEC_SCRIPT_SUB   = 1,                         /* SGR ?5  */
    DEC_SCRIPT_NONE  = 2                          /* SGR ?24 */
} dec_script_t;
void dec_script(FILE *out, int s);

/* Text colour with the colour ribbon (LA75R-KC). Neither the LA75 Plus
 * manual nor the PPL2 RM documents a text-colour command in DEC mode;
 * this is ANSI SGR 30 + c, as used by other DEC colour printers. Black
 * is SGR 30, not 39 (default colour), in case only 30-37 are known.
 * Unconfirmed on hardware: see requirements/la75-colour/. */
typedef enum {
    DEC_COLOUR_BLACK   = 0,                       /* SGR 30 */
    DEC_COLOUR_RED     = 1,                       /* SGR 31 */
    DEC_COLOUR_GREEN   = 2,                       /* SGR 32 */
    DEC_COLOUR_YELLOW  = 3,                       /* SGR 33 */
    DEC_COLOUR_BLUE    = 4,                       /* SGR 34 */
    DEC_COLOUR_MAGENTA = 5,                       /* SGR 35 */
    DEC_COLOUR_CYAN    = 6                        /* SGR 36 */
} dec_colour_t;
void dec_colour(FILE *out, int c);

/* ----- character sets (C-7, C-11; RM 7-69, 7-73) ----- */
/* SCS: designate a 94-character set into G0..G3 (ESC ( ) * + final) or
 * a 96-character set into G1..G3 (ESC - . / final). `final` is the
 * Table C-11 designator, one or two characters (e.g. "B" ASCII,
 * "0" DEC Special Graphics, ">" DEC Technical, "A" ISO Latin-1
 * Supplemental). Return -1 (and emit nothing) for a bad G set or final. */
int  dec_designate_94(FILE *out, int g, const char *final);
int  dec_designate_96(FILE *out, int g, const char *final);
void dec_ls0(FILE *out);                          /* SI: G0 into GL */
void dec_ls1(FILE *out);                          /* SO: G1 into GL */
void dec_ls1r(FILE *out);                         /* ESC ~: G1 into GR */
void dec_ss2(FILE *out);                          /* ESC N: next char from G2 */
void dec_ss3(FILE *out);                          /* ESC O: next char from G3 */

/* Table C-11 final for the 96-character supplemental set matching an
 * iconv charset name ("ISO-8859-1", "iso8859-1", "LATIN1", ...).
 * ISO 8859-1, -2, -5, -7, -8 and -9 are supported (-2 and -5 need the
 * optional cartridge). Returns NULL for anything else. */
const char *dec_iso8859_final(const char *charset);

/* ----- string mappers (return -1 on unknown name) ----- */
int dec_quality_from_name(const char *name);      /* draft|lq|nlq */
int dec_script_from_name(const char *name);       /* super|sub|none */
int dec_colour_from_name(const char *name);       /* black|red|green|yellow|blue|magenta|cyan */

#endif /* DEC_CODES_H */

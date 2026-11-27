/*
 * ibm_codes - IBM Proprinter X24E byte emitters.
 *
 * Counterpart to escp_codes for printers in IBM Proprinter X24E
 * emulation, primarily the DEC LA75 Plus. Every command is taken from
 * Appendix D of the LA75 Plus manual
 * (reference/la75plus/LA75-Plus-Manual.pdf); the table is cited on
 * each function. Strict X24E only: no PP-404 "native" ESC [ extensions.
 *
 * Several X24E codes share bytes with different Epson meanings
 * (ESC P, ESC 5, ESC G/H, DC2): do not mix the two modules on one
 * stream.
 *
 * Byte output and write-error handling reuse the escp_emit* primitives.
 */

#ifndef IBM_CODES_H
#define IBM_CODES_H

#include <stdio.h>
#include <stddef.h>

/* ----- control characters (Table D-2) ----- */
void ibm_bell(FILE *out);                         /* BEL */
void ibm_bs(FILE *out);                           /* BS  */
void ibm_ht(FILE *out);                           /* HT  */
void ibm_lf(FILE *out);                           /* LF  */
void ibm_vt(FILE *out);                           /* VT  */
void ibm_ff(FILE *out);                           /* FF  */
void ibm_cr(FILE *out);                           /* CR  */
void ibm_double_width_line(FILE *out);            /* SO  */
void ibm_cancel_double_width_line(FILE *out);     /* DC4 */
void ibm_condensed(FILE *out);                    /* SI  (17.1 cpi) */
void ibm_select(FILE *out);                       /* DC1 */
void ibm_deselect(FILE *out);                     /* DC3 */
void ibm_cancel(FILE *out);                       /* CAN */

/* ----- terminal management (Table D-3) ----- */
void ibm_init(FILE *out);                         /* ESC @ */
/* ESC [ T 04 00 00 00 hi lo. Returns -1 (and emits nothing) if the
 * code page is not one the LA75 Plus lists. */
int  ibm_code_page(FILE *out, int cp);

/* ----- pitch and quality (Tables D-2, D-5) ----- */
void ibm_pica(FILE *out);                         /* DC2   */
void ibm_elite(FILE *out);                        /* ESC : */
/* 10|12|17 -> DC2 | ESC : | SI. Returns -1 for any other pitch. */
int  ibm_cpi(FILE *out, int cpi);
void ibm_proportional(FILE *out, int on);         /* ESC P n */
void ibm_nlq(FILE *out, int on);                  /* ESC G / ESC H */

typedef enum {
    IBM_QUALITY_DRAFT = 0,
    IBM_QUALITY_LQ    = 1
} ibm_quality_t;
/* ESC I n: sets quality and pitch together (10|12|17).
 * Returns -1 for an unsupported pitch. */
int  ibm_print_mode(FILE *out, int quality, int cpi);
void ibm_print_mode_proportional(FILE *out);      /* ESC I 03 */

/* ----- style (Table D-5) ----- */
void ibm_bold(FILE *out, int on);                 /* ESC E / ESC F */
void ibm_underline(FILE *out, int on);            /* ESC - n */
void ibm_overline(FILE *out, int on);             /* ESC _ n */
void ibm_double_width(FILE *out, int on);         /* ESC W n */
/* ESC [ @ 04 00 00 00 P1 P2. Each argument is 0 (unchanged), 1 (single)
 * or 2 (double): P1 = spacing<<4 | height, P2 = width. */
void ibm_char_size(FILE *out, int spacing, int height, int width);
void ibm_double_height(FILE *out, int on);        /* ibm_char_size(0, on?2:1, 0) */

typedef enum {
    IBM_SCRIPT_SUPER = 0,
    IBM_SCRIPT_SUB   = 1,
    IBM_SCRIPT_NONE  = 2
} ibm_script_t;
void ibm_script(FILE *out, int s);                /* ESC S n / ESC T */

typedef enum {
    IBM_COLOR_BLACK   = 0,
    IBM_COLOR_MAGENTA = 1,
    IBM_COLOR_CYAN    = 2,
    IBM_COLOR_BLUE    = 3,
    IBM_COLOR_YELLOW  = 4,
    IBM_COLOR_RED     = 5,
    IBM_COLOR_GREEN   = 6
} ibm_color_t;
void ibm_color(FILE *out, int c);                 /* ESC r n */

/* ----- vertical form handling (Tables D-4, D-7) ----- */
void ibm_line_spacing_1_8(FILE *out);             /* ESC 0 */
void ibm_line_spacing_7_72(FILE *out);            /* ESC 1 */
/* ESC A n ESC 2 -- ESC A only stores n/72"; ESC 2 activates it. */
void ibm_line_spacing_72(FILE *out, int n);
void ibm_line_spacing_216(FILE *out, int n);      /* ESC 3 n */
void ibm_feed_216(FILE *out, int n);              /* ESC J n */
/* 8 -> ESC 0, otherwise ESC A (72/n) ESC 2. n must be 1..72. */
void ibm_lpi(FILE *out, int n);
void ibm_top_of_form(FILE *out);                  /* ESC 4 */
void ibm_auto_lf(FILE *out, int on);              /* ESC 5 n */
void ibm_page_lines(FILE *out, int n);            /* ESC C n */
void ibm_page_inches(FILE *out, int n);           /* ESC C NUL n */
void ibm_skip_perf(FILE *out, int n);             /* ESC N n */
void ibm_no_skip_perf(FILE *out);                 /* ESC O */

/* ----- horizontal form handling (Table D-5) ----- */
void ibm_margins(FILE *out, int left, int right); /* ESC X l r */
void ibm_h_rel(FILE *out, int n);                 /* ESC d nL nH, 1/120" */
void ibm_clear_htabs(FILE *out);                  /* ESC D NUL */
void ibm_clear_vtabs(FILE *out);                  /* ESC B NUL */
void ibm_default_htabs(FILE *out);                /* ESC R */
void ibm_unidirectional(FILE *out, int on);       /* ESC U n */

/* ----- character set (Table D-9) ----- */
void ibm_char_set_1(FILE *out);                   /* ESC 7 */
void ibm_char_set_2(FILE *out);                   /* ESC 6 */

/* ----- text with CR/LF line endings ----- */
/* Write n bytes of text, turning each bare LF into CR LF. *last holds
 * the previous byte written (initialise to 0) so a CR LF split across
 * calls is not doubled. Only for text: never pass escape sequences. */
void ibm_textn_crlf(FILE *out, const char *s, size_t n, int *last);

/* ----- string mappers (return -1 on unknown name) ----- */
int ibm_quality_from_name(const char *name);      /* draft|lq */
int ibm_script_from_name(const char *name);       /* super|sub|none */
int ibm_color_from_name(const char *name);

#endif /* IBM_CODES_H */

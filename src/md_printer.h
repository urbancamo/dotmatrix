/*
 * md_printer - printer backend interface for the Markdown renderer.
 *
 * md_main.c renders Markdown without knowing the printer's command set:
 * every control sequence goes through the md_printer object below.
 * Each binary links exactly one backend, which defines md_printer:
 *
 *     escpmd   <- md_escp.c   (Epson ESC/P 2, via escp_codes)
 *     ibmppmd  <- md_ibm.c    (IBM Proprinter X24E, via ibm_codes)
 *     decppmd  <- md_dec.c    (DEC PPL2, via dec_codes)
 *
 * Hooks marked "optional" may be NULL; the comment on each says what
 * the renderer does instead. Leaving them all NULL gives exactly the
 * output the renderer produced before they existed.
 *
 * All emitters write to a caller-supplied FILE * (the renderer's
 * staging stream), so the renderer can route the bytes through its
 * word-wrap state.
 */

#ifndef MD_PRINTER_H
#define MD_PRINTER_H

#include <stdio.h>

/* Body style chosen on the command line; the prologue establishes it. */
/* Text colours for the optional colour hook, in ANSI order. */
typedef enum {
    MD_COLOUR_BLACK   = 0,
    MD_COLOUR_RED     = 1,
    MD_COLOUR_GREEN   = 2,
    MD_COLOUR_YELLOW  = 3,
    MD_COLOUR_BLUE    = 4,
    MD_COLOUR_MAGENTA = 5,
    MD_COLOUR_CYAN    = 6
} md_colour_t;

typedef struct {
    int cpi;
    int font;            /* backend font id; ignored when font == NULL */
    int quality;         /* backend quality id */
    int lpi;
    int left_margin;     /* -1 = unset */
    int right_margin;    /* -1 = unset */
    const char *charset; /* --charset: iconv name of the output encoding */
} md_body_t;

typedef struct {
    /* ----- identity, defaults and help text ----- */
    const char *prog_name;
    const char *version;
    const char *summary;          /* help: what the output stream is */
    const char *cpi_help;         /* help: e.g. "10|12|15" */
    const char *cpi_list;         /* errors: e.g. "10, 12 or 15" */
    const char *quality_help;     /* optional: e.g. "draft|lq|nlq"; NULL: "draft|lq" */
    const char *default_charset;
    const char *example_printer;  /* help examples: lp -d NAME */
    const char *newline;          /* line ending: "\n" or "\r\n" */
    int default_cpi;
    int default_font;
    int default_quality;
    int draft_quality;            /* quality id used for code blocks */
    int max_lpi;
    int code_font;                /* font for code and tables */
    int wrap_by_default;          /* no --page-width/margins: wrap at columns_at(cpi) */

    /* ----- CLI validation ----- */
    int (*valid_cpi)(int cpi);
    int (*font_from_name)(const char *name);     /* NULL: no --font */
    int (*quality_from_name)(const char *name);
    /* Optional: line spacings the printer supports, and how to list
     * them in errors ("2, 3, 4, 6, 8 or 12"). NULL: any 1..max_lpi. */
    int (*valid_lpi)(int lpi);
    const char *lpi_list;
    /* Optional: 1 if --charset NAME can be used. NULL: anything
     * iconv accepts. */
    int (*valid_charset)(const char *name);

    /* ----- document framing ----- */
    /* Optional: called once with the body style before anything is
     * rendered, even with --no-init (which skips the prologue). For
     * backends that keep state such as the current pitch. Emits
     * nothing. */
    void (*setup)(const md_body_t *body);
    void (*prologue)(FILE *out, const md_body_t *body);
    void (*reset)(FILE *out);
    void (*ff)(FILE *out);

    /* ----- style toggles ----- */
    void (*bold)(FILE *out, int on);
    void (*italic)(FILE *out, int on);   /* NULL: renderer uses underline */
    void (*underline)(FILE *out, int on);
    void (*double_width)(FILE *out, int on);
    void (*double_height)(FILE *out, int on); /* optional: NULL skips it */
    void (*font)(FILE *out, int font);   /* NULL: printer has no fonts */
    void (*quality)(FILE *out, int quality);
    void (*cpi)(FILE *out, int cpi);
    /* Condensed on/off. Off must leave the printer at body->cpi. */
    void (*condensed)(FILE *out, int on, const md_body_t *body);
    /* Optional: ~~strike-through~~. NULL: underline. */
    void (*strike)(FILE *out, int on);
    /* Optional: link text. NULL: underline. */
    void (*link)(FILE *out, int on);
    /* Optional: select a text colour (md_colour_t), used only with
     * --colour. NULL: --colour is rejected. */
    void (*colour)(FILE *out, int colour);

    /* ----- characters ----- */
    /* Optional: print a character the output charset lacks. Called for
     * each non-ASCII code point that --charset cannot encode, before
     * iconv's transliteration. Writes at most 8 bytes to buf and returns
     * how many, or 0 to let iconv handle it. The bytes must print as
     * ONE column: all but the last are zero-width (e.g. a single shift)
     * and the last is the printed byte. None may be 0x00 or 0x20.
     * NULL: iconv handles every character. */
    int (*encode_char)(long codepoint, unsigned char *buf);

    /* ----- page geometry ----- */
    /* Printable columns at the given pitch when no --page-width is set. */
    int (*columns_at)(int cpi);
    /* Pick a pitch (and whether to add condensed) so a table of
     * table_width columns fits. page_width > 0 overrides columns_at.
     * Returns 1 if condensed should be used; sets *cpi_out. */
    int (*table_style)(int page_width, int body_cpi, int table_width,
                       int *cpi_out);
} md_printer_t;

extern const md_printer_t md_printer;

#endif /* MD_PRINTER_H */

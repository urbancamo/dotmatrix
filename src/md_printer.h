/*
 * md_printer - printer backend interface for the Markdown renderer.
 *
 * escpmd.c renders Markdown without knowing the printer's command set:
 * every control sequence goes through the md_printer object below.
 * Each binary links exactly one backend, which defines md_printer:
 *
 *     escpmd   <- md_escp.c   (Epson ESC/P 2, via escp_codes)
 *     ibmppmd  <- md_ibm.c    (IBM Proprinter X24E, via ibm_codes)
 *
 * All emitters write to a caller-supplied FILE * (the renderer's
 * staging stream), so the renderer can route the bytes through its
 * word-wrap state.
 */

#ifndef MD_PRINTER_H
#define MD_PRINTER_H

#include <stdio.h>

/* Body style chosen on the command line; the prologue establishes it. */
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

    /* ----- document framing ----- */
    void (*prologue)(FILE *out, const md_body_t *body);
    void (*reset)(FILE *out);
    void (*ff)(FILE *out);

    /* ----- style toggles ----- */
    void (*bold)(FILE *out, int on);
    void (*italic)(FILE *out, int on);   /* NULL: renderer uses underline */
    void (*underline)(FILE *out, int on);
    void (*double_width)(FILE *out, int on);
    void (*double_height)(FILE *out, int on);
    void (*font)(FILE *out, int font);   /* NULL: printer has no fonts */
    void (*quality)(FILE *out, int quality);
    void (*cpi)(FILE *out, int cpi);
    /* Condensed on/off. Off must leave the printer at body->cpi. */
    void (*condensed)(FILE *out, int on, const md_body_t *body);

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

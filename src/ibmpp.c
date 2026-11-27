/*
 * ibmpp - emit IBM Proprinter X24E control sequences.
 *
 * Sibling of escp(1) for printers in IBM Proprinter X24E emulation,
 * primarily the DEC LA75 Plus on its parallel port. Options are
 * processed in command-line order so invocations can be chained:
 *
 *     { ibmpp --init --cpi 12 ; ibmpp --crlf < notes.txt ; ibmpp --ff ; } > /dev/lp0
 *
 * Unix text ends lines with a bare LF, but the X24E needs CR LF;
 * --crlf copies stdin to stdout with that translation.
 *
 * All X24E knowledge lives in ibm_codes.c; this file is only the
 * command-line front end.
 */

#define _POSIX_C_SOURCE 200809L

#include "escp_codes.h"
#include "ibm_codes.h"

#include <ctype.h>
#include <errno.h>
#include <getopt.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROG_NAME    "ibmpp"
#define PROG_VERSION "1.0.0"

static FILE *out = NULL;

static void die(const char *fmt, ...)
{
    va_list ap;
    fprintf(stderr, "%s: ", PROG_NAME);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    exit(2);
}

static long parse_long(const char *s, long lo, long hi, const char *name)
{
    char *end;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0')
        die("%s: not an integer: '%s'", name, s);
    if (v < lo || v > hi)
        die("%s: value %ld out of range [%ld..%ld]", name, v, lo, hi);
    return v;
}

static int parse_on_off(const char *s, const char *name)
{
    if (strcmp(s, "on")  == 0 || strcmp(s, "1") == 0) return 1;
    if (strcmp(s, "off") == 0 || strcmp(s, "0") == 0) return 0;
    die("%s: expected 'on' or 'off', got '%s'", name, s);
    return 0;
}

/* Split "A,B" in place; returns the part after the comma or NULL. */
static char *split_comma(char *s)
{
    char *comma = strchr(s, ',');
    if (!comma) return NULL;
    *comma = '\0';
    return comma + 1;
}

static void cmd_raw(const char *hex)
{
    size_t len = strlen(hex);
    if (len == 0) return;
    unsigned char *buf = malloc(len);
    if (!buf) die("out of memory");
    size_t n = 0;
    const char *p = hex;
    while (*p) {
        while (*p && (isspace((unsigned char)*p) || *p == ',' || *p == ':'))
            p++;
        if (!*p) break;
        if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) p += 2;
        if (!isxdigit((unsigned char)p[0]) || !isxdigit((unsigned char)p[1])) {
            free(buf);
            die("--raw: expected pairs of hex digits near '%s'", p);
        }
        char pair[3] = { p[0], p[1], 0 };
        buf[n++] = (unsigned char)strtol(pair, NULL, 16);
        p += 2;
    }
    escp_emit(out, buf, n);
    free(buf);
}

static void cmd_crlf(void)
{
    char buf[8192];
    size_t n;
    int last = 0;
    while ((n = fread(buf, 1, sizeof buf, stdin)) > 0)
        ibm_textn_crlf(out, buf, n, &last);
    if (ferror(stdin)) die("--crlf: read error on stdin: %s", strerror(errno));
}

static void cmd_print_mode(char *arg)
{
    if (strcmp(arg, "proportional") == 0) {
        ibm_print_mode_proportional(out);
        return;
    }
    char *cpi_s = split_comma(arg);
    int q = ibm_quality_from_name(arg);
    if (q < 0) die("--print-mode: expected draft|lq[,CPI] or proportional, got '%s'", arg);
    int cpi = cpi_s ? (int)parse_long(cpi_s, 10, 17, "--print-mode") : 10;
    if (ibm_print_mode(out, q, cpi) < 0)
        die("--print-mode: pitch must be 10, 12 or 17 (got %d)", cpi);
}

static void cmd_margins(char *arg)
{
    char *right_s = split_comma(arg);
    if (!right_s) die("--margins: expected LEFT,RIGHT (e.g. 5,75)");
    int left  = (int)parse_long(arg,     0, 255, "--margins left");
    int right = (int)parse_long(right_s, 1, 255, "--margins right");
    if (left >= right) die("--margins: left (%d) must be less than right (%d)", left, right);
    ibm_margins(out, left, right);
}

enum {
    OPT_BELL = 256, OPT_BS, OPT_HT, OPT_LF, OPT_VT, OPT_FF, OPT_CR,
    OPT_DW_LINE, OPT_CANCEL_DW_LINE, OPT_CONDENSED,
    OPT_SELECT, OPT_DESELECT, OPT_CANCEL,
    OPT_INIT, OPT_RESET, OPT_CODE_PAGE,
    OPT_PICA, OPT_ELITE, OPT_CPI, OPT_PROPORTIONAL,
    OPT_QUALITY, OPT_PRINT_MODE,
    OPT_BOLD, OPT_UNDERLINE, OPT_OVERLINE, OPT_DW, OPT_DH,
    OPT_SCRIPT, OPT_COLOR,
    OPT_LINE_SPACING, OPT_LS_72, OPT_LS_216, OPT_FEED_216, OPT_LPI,
    OPT_TOP_OF_FORM, OPT_AUTO_LF,
    OPT_PAGE_LINES, OPT_PAGE_INCHES, OPT_SKIP_PERF, OPT_NO_SKIP_PERF,
    OPT_MARGINS, OPT_HREL,
    OPT_CLEAR_HTABS, OPT_CLEAR_VTABS, OPT_DEFAULT_HTABS, OPT_UNIDIRECTIONAL,
    OPT_CHAR_SET,
    OPT_RAW, OPT_TEXT, OPT_CRLF
};

static const struct option long_opts[] = {
    { "bell",                     no_argument,       0, OPT_BELL },
    { "bs",                       no_argument,       0, OPT_BS },
    { "ht",                       no_argument,       0, OPT_HT },
    { "lf",                       no_argument,       0, OPT_LF },
    { "vt",                       no_argument,       0, OPT_VT },
    { "ff",                       no_argument,       0, OPT_FF },
    { "cr",                       no_argument,       0, OPT_CR },
    { "double-width-line",        no_argument,       0, OPT_DW_LINE },
    { "cancel-double-width-line", no_argument,       0, OPT_CANCEL_DW_LINE },
    { "condensed",                no_argument,       0, OPT_CONDENSED },
    { "select",                   no_argument,       0, OPT_SELECT },
    { "deselect",                 no_argument,       0, OPT_DESELECT },
    { "cancel",                   no_argument,       0, OPT_CANCEL },

    { "init",                     no_argument,       0, OPT_INIT },
    { "reset",                    no_argument,       0, OPT_RESET },
    { "code-page",                required_argument, 0, OPT_CODE_PAGE },

    { "pica",                     no_argument,       0, OPT_PICA },
    { "elite",                    no_argument,       0, OPT_ELITE },
    { "cpi",                      required_argument, 0, OPT_CPI },
    { "proportional",             required_argument, 0, OPT_PROPORTIONAL },
    { "quality",                  required_argument, 0, OPT_QUALITY },
    { "print-mode",               required_argument, 0, OPT_PRINT_MODE },

    { "bold",                     required_argument, 0, OPT_BOLD },
    { "underline",                required_argument, 0, OPT_UNDERLINE },
    { "overline",                 required_argument, 0, OPT_OVERLINE },
    { "double-width",             required_argument, 0, OPT_DW },
    { "double-height",            required_argument, 0, OPT_DH },
    { "script",                   required_argument, 0, OPT_SCRIPT },
    { "color",                    required_argument, 0, OPT_COLOR },
    { "colour",                   required_argument, 0, OPT_COLOR },

    { "line-spacing",             required_argument, 0, OPT_LINE_SPACING },
    { "line-spacing-72",          required_argument, 0, OPT_LS_72 },
    { "line-spacing-216",         required_argument, 0, OPT_LS_216 },
    { "feed-216",                 required_argument, 0, OPT_FEED_216 },
    { "lpi",                      required_argument, 0, OPT_LPI },
    { "top-of-form",              no_argument,       0, OPT_TOP_OF_FORM },
    { "auto-lf",                  required_argument, 0, OPT_AUTO_LF },
    { "page-lines",               required_argument, 0, OPT_PAGE_LINES },
    { "page-inches",              required_argument, 0, OPT_PAGE_INCHES },
    { "skip-perf",                required_argument, 0, OPT_SKIP_PERF },
    { "no-skip-perf",             no_argument,       0, OPT_NO_SKIP_PERF },

    { "margins",                  required_argument, 0, OPT_MARGINS },
    { "h-rel",                    required_argument, 0, OPT_HREL },
    { "clear-htabs",              no_argument,       0, OPT_CLEAR_HTABS },
    { "clear-vtabs",              no_argument,       0, OPT_CLEAR_VTABS },
    { "default-htabs",            no_argument,       0, OPT_DEFAULT_HTABS },
    { "unidirectional",           required_argument, 0, OPT_UNIDIRECTIONAL },

    { "char-set",                 required_argument, 0, OPT_CHAR_SET },

    { "raw",                      required_argument, 0, OPT_RAW },
    { "text",                     required_argument, 0, OPT_TEXT },
    { "crlf",                     no_argument,       0, OPT_CRLF },

    { "output",                   required_argument, 0, 'o' },
    { "help",                     no_argument,       0, 'h' },
    { "version",                  no_argument,       0, 'V' },
    { 0, 0, 0, 0 }
};

static void usage(FILE *fp)
{
    fprintf(fp,
"Usage: %s [OPTIONS...]\n"
"\n"
"Emit IBM Proprinter X24E control sequences to stdout (or to FILE).\n"
"Each option is processed in command-line order, so the byte sequence\n"
"reflects the order you specify.\n"
"\n"
"General:\n"
"  -o, --output FILE        write output to FILE instead of stdout\n"
"  -i, --init  / --reset    ESC @  (reset to set-up defaults)\n"
"  --crlf                   copy stdin to output, turning LF into CR LF\n"
"  -h, --help               this help\n"
"  -V, --version            print version\n"
"\n"
"Control bytes:\n"
"  --bell --bs --ht --lf --vt --ff --cr --cancel --select --deselect\n"
"\n"
"Pitch and quality:\n"
"  --pica | --elite | --cpi {10|12|17}   (DC2 | ESC : | SI)\n"
"  --condensed | --double-width-line | --cancel-double-width-line\n"
"  --proportional on|off\n"
"  --quality draft|lq                    NLQ off/on (ESC H / ESC G)\n"
"  --print-mode draft|lq[,CPI]           ESC I: quality and pitch together\n"
"  --print-mode proportional\n"
"\n"
"Style:\n"
"  --bold on|off            --underline on|off     --overline on|off\n"
"  --double-width on|off    --double-height on|off\n"
"  --script super|sub|none\n"
"  --color black|magenta|cyan|blue|yellow|red|green  (colour ribbon)\n"
"\n"
"Vertical:\n"
"  --line-spacing 1/6|1/8|7/72            --lpi N (1..72)\n"
"  --line-spacing-72 N  (1..255) n/72\"    --line-spacing-216 N (0..255)\n"
"  --feed-216 N (0..255)                  --top-of-form\n"
"  --page-lines N (1..127)                --page-inches N (1..22)\n"
"  --skip-perf N (1..127) | --no-skip-perf\n"
"  --auto-lf on|off         printer adds LF after every CR (ESC 5)\n"
"\n"
"Horizontal:\n"
"  --margins L,R            ESC X: left and right margin columns\n"
"  --h-rel N (0..65535)     move right N/120\"\n"
"  --clear-htabs | --clear-vtabs | --default-htabs\n"
"  --unidirectional on|off\n"
"\n"
"Character set:\n"
"  --char-set 1|2\n"
"  --code-page N            437 850 860 863 865 857 220 210 190 (852 866 cartridge)\n"
"\n"
"Misc:\n"
"  --text \"STRING\"          emit STRING as-is\n"
"  --raw HEX                emit raw bytes (e.g. --raw 1b40 or '1B 40')\n"
"\n"
"Examples:\n"
"  %s --init --cpi 12 --bold on --text Hello --bold off --cr --lf\n"
"  %s --init --print-mode lq,10 --crlf --ff < notes.txt > /dev/lp0\n",
        PROG_NAME, PROG_NAME, PROG_NAME);
}

int main(int argc, char **argv)
{
    out = stdout;
    escp_set_progname(PROG_NAME);

    int c;
    while ((c = getopt_long(argc, argv, "ho:Vi", long_opts, NULL)) != -1) {
        switch (c) {
            case 'h': usage(stdout); return 0;
            case 'V': printf("%s %s\n", PROG_NAME, PROG_VERSION); return 0;
            case 'o':
                if (out != stdout) fclose(out);
                out = fopen(optarg, "wb");
                if (!out) die("cannot open '%s': %s", optarg, strerror(errno));
                break;
            case 'i':
            case OPT_INIT:
            case OPT_RESET: ibm_init(out); break;
            case OPT_CODE_PAGE: {
                int cp = (int)parse_long(optarg, 0, 65535, "--code-page");
                if (ibm_code_page(out, cp) < 0)
                    die("--code-page: %d is not supported by the printer", cp);
                break;
            }

            case OPT_BELL:             ibm_bell(out); break;
            case OPT_BS:               ibm_bs(out); break;
            case OPT_HT:               ibm_ht(out); break;
            case OPT_LF:               ibm_lf(out); break;
            case OPT_VT:               ibm_vt(out); break;
            case OPT_FF:               ibm_ff(out); break;
            case OPT_CR:               ibm_cr(out); break;
            case OPT_DW_LINE:          ibm_double_width_line(out); break;
            case OPT_CANCEL_DW_LINE:   ibm_cancel_double_width_line(out); break;
            case OPT_CONDENSED:        ibm_condensed(out); break;
            case OPT_SELECT:           ibm_select(out); break;
            case OPT_DESELECT:         ibm_deselect(out); break;
            case OPT_CANCEL:           ibm_cancel(out); break;

            case OPT_PICA:  ibm_pica(out); break;
            case OPT_ELITE: ibm_elite(out); break;
            case OPT_CPI: {
                int cpi = (int)parse_long(optarg, 10, 17, "--cpi");
                if (ibm_cpi(out, cpi) < 0)
                    die("--cpi: expected 10, 12 or 17 (got %d)", cpi);
                break;
            }
            case OPT_PROPORTIONAL:
                ibm_proportional(out, parse_on_off(optarg, "--proportional"));
                break;
            case OPT_QUALITY: {
                int q = ibm_quality_from_name(optarg);
                if (q < 0) die("--quality: expected 'draft' or 'lq', got '%s'", optarg);
                ibm_nlq(out, q == IBM_QUALITY_LQ);
                break;
            }
            case OPT_PRINT_MODE: cmd_print_mode(optarg); break;

            case OPT_BOLD:
                ibm_bold(out, parse_on_off(optarg, "--bold"));
                break;
            case OPT_UNDERLINE:
                ibm_underline(out, parse_on_off(optarg, "--underline"));
                break;
            case OPT_OVERLINE:
                ibm_overline(out, parse_on_off(optarg, "--overline"));
                break;
            case OPT_DW:
                ibm_double_width(out, parse_on_off(optarg, "--double-width"));
                break;
            case OPT_DH:
                ibm_double_height(out, parse_on_off(optarg, "--double-height"));
                break;
            case OPT_SCRIPT: {
                int s = ibm_script_from_name(optarg);
                if (s < 0) die("--script: expected super|sub|none, got '%s'", optarg);
                ibm_script(out, s);
                break;
            }
            case OPT_COLOR: {
                int col = ibm_color_from_name(optarg);
                if (col < 0) die("--color: unknown colour '%s'", optarg);
                ibm_color(out, col);
                break;
            }

            case OPT_LINE_SPACING:
                if (strcmp(optarg, "1/8") == 0)       ibm_line_spacing_1_8(out);
                else if (strcmp(optarg, "1/6") == 0)  ibm_lpi(out, 6);
                else if (strcmp(optarg, "7/72") == 0) ibm_line_spacing_7_72(out);
                else die("--line-spacing: expected '1/6', '1/8' or '7/72' (got '%s')", optarg);
                break;
            case OPT_LS_72:
                ibm_line_spacing_72(out, (int)parse_long(optarg, 1, 255, "--line-spacing-72"));
                break;
            case OPT_LS_216:
                ibm_line_spacing_216(out, (int)parse_long(optarg, 0, 255, "--line-spacing-216"));
                break;
            case OPT_FEED_216:
                ibm_feed_216(out, (int)parse_long(optarg, 0, 255, "--feed-216"));
                break;
            case OPT_LPI:
                ibm_lpi(out, (int)parse_long(optarg, 1, 72, "--lpi"));
                break;
            case OPT_TOP_OF_FORM: ibm_top_of_form(out); break;
            case OPT_AUTO_LF:
                ibm_auto_lf(out, parse_on_off(optarg, "--auto-lf"));
                break;
            case OPT_PAGE_LINES:
                ibm_page_lines(out, (int)parse_long(optarg, 1, 127, "--page-lines"));
                break;
            case OPT_PAGE_INCHES:
                ibm_page_inches(out, (int)parse_long(optarg, 1, 22, "--page-inches"));
                break;
            case OPT_SKIP_PERF:
                ibm_skip_perf(out, (int)parse_long(optarg, 1, 127, "--skip-perf"));
                break;
            case OPT_NO_SKIP_PERF: ibm_no_skip_perf(out); break;

            case OPT_MARGINS: cmd_margins(optarg); break;
            case OPT_HREL:
                ibm_h_rel(out, (int)parse_long(optarg, 0, 65535, "--h-rel"));
                break;
            case OPT_CLEAR_HTABS:   ibm_clear_htabs(out); break;
            case OPT_CLEAR_VTABS:   ibm_clear_vtabs(out); break;
            case OPT_DEFAULT_HTABS: ibm_default_htabs(out); break;
            case OPT_UNIDIRECTIONAL:
                ibm_unidirectional(out, parse_on_off(optarg, "--unidirectional"));
                break;

            case OPT_CHAR_SET:
                if (parse_long(optarg, 1, 2, "--char-set") == 1) ibm_char_set_1(out);
                else                                             ibm_char_set_2(out);
                break;

            case OPT_RAW:  cmd_raw(optarg); break;
            case OPT_TEXT: escp_text(out, optarg); break;
            case OPT_CRLF: cmd_crlf(); break;

            case '?':
            default:
                fprintf(stderr, "Try '%s --help'\n", PROG_NAME);
                return 2;
        }
    }

    if (optind == 1 && argc == 1) {
        usage(stderr);
        return 2;
    }

    if (out != stdout) fclose(out);
    return 0;
}

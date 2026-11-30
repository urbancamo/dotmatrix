/*
 * decpp - emit DEC PPL2 control sequences.
 *
 * Sibling of escp(1) and ibmpp(1) for the DEC LA75 Plus in its native
 * DEC PPL2 mode. Options are processed in command-line order so
 * invocations can be chained:
 *
 *     { decpp --init --charset ISO-8859-1 --cpi 12 ; decpp --crlf < notes.txt ; decpp --ff ; } > /dev/lp0
 *
 * --init sends DECSTR, which also switches a printer that is in IBM
 * Proprinter X24E emulation back to DEC mode. Unix text ends lines with
 * a bare LF; --crlf copies stdin to stdout as CR LF.
 *
 * All PPL2 knowledge lives in dec_codes.c; this file is only the
 * command-line front end.
 */

#define _POSIX_C_SOURCE 200809L

#include "dm_io.h"
#include "dec_codes.h"

#include <ctype.h>
#include <errno.h>
#include <getopt.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROG_NAME    "decpp"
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
    dm_emit(out, buf, n);
    free(buf);
}

static void cmd_crlf(void)
{
    char buf[8192];
    size_t n;
    int last = 0;
    while ((n = fread(buf, 1, sizeof buf, stdin)) > 0)
        dm_textn_crlf(out, buf, n, &last);
    if (ferror(stdin)) die("--crlf: read error on stdin: %s", strerror(errno));
}

static void cmd_margins(char *arg)
{
    char *right_s = split_comma(arg);
    if (!right_s) die("--margins: expected LEFT,RIGHT (e.g. 6,75)");
    int left  = (int)parse_long(arg,     0, 255, "--margins left");
    int right = (int)parse_long(right_s, 0, 255, "--margins right");
    /* 0 leaves a margin unchanged; otherwise the printer ignores L > R. */
    if (left > 0 && right > 0 && left > right)
        die("--margins: left (%d) must not be greater than right (%d)", left, right);
    dec_margins(out, left, right);
}

/* --designate G,FINAL / --designate96 G,FINAL */
static void cmd_designate(char *arg, int is96)
{
    const char *name = is96 ? "--designate96" : "--designate";
    char *final = split_comma(arg);
    if (!final) die("%s: expected G,FINAL (e.g. 2,0 for DEC Special Graphics into G2)", name);
    int g = (int)parse_long(arg, is96 ? 1 : 0, 3, name);
    int r = is96 ? dec_designate_96(out, g, final) : dec_designate_94(out, g, final);
    if (r < 0) die("%s: '%s' is not a valid character set final", name, final);
}

static void cmd_charset(const char *arg)
{
    const char *final = dec_iso8859_final(arg);
    if (!final)
        die("--charset: '%s' is not an ISO 8859 set the printer has "
            "(ISO-8859-1, -2, -5, -7, -8, -9)", arg);
    dec_designate_96(out, 1, final);
    dec_ls1r(out);
}

enum {
    OPT_BELL = 256, OPT_BS, OPT_HT, OPT_LF, OPT_VT, OPT_FF, OPT_CR,
    OPT_INIT, OPT_RIS, OPT_PROTOCOL,
    OPT_CPI, OPT_EXPANDED, OPT_PITCH, OPT_QUALITY,
    OPT_BOLD, OPT_ITALIC, OPT_UNDERLINE, OPT_DOUBLE_UNDERLINE, OPT_STRIKE,
    OPT_OVERLINE, OPT_SCRIPT, OPT_ATTRS_OFF, OPT_COLOUR,
    OPT_LPI, OPT_PAGE_LINES, OPT_MARGINS,
    OPT_LNM, OPT_CRNLM, OPT_AUTOWRAP, OPT_UNIDIRECTIONAL,
    OPT_CHARSET, OPT_DESIGNATE, OPT_DESIGNATE96,
    OPT_LS0, OPT_LS1, OPT_LS1R, OPT_SS2, OPT_SS3,
    OPT_RAW, OPT_TEXT, OPT_CRLF
};

static const struct option long_opts[] = {
    { "bell",             no_argument,       0, OPT_BELL },
    { "bs",               no_argument,       0, OPT_BS },
    { "ht",               no_argument,       0, OPT_HT },
    { "lf",               no_argument,       0, OPT_LF },
    { "vt",               no_argument,       0, OPT_VT },
    { "ff",               no_argument,       0, OPT_FF },
    { "cr",               no_argument,       0, OPT_CR },

    { "init",             no_argument,       0, OPT_INIT },
    { "reset",            no_argument,       0, OPT_INIT },
    { "ris",              no_argument,       0, OPT_RIS },
    { "protocol",         required_argument, 0, OPT_PROTOCOL },

    { "cpi",              required_argument, 0, OPT_CPI },
    { "expanded",         required_argument, 0, OPT_EXPANDED },
    { "pitch",            required_argument, 0, OPT_PITCH },
    { "quality",          required_argument, 0, OPT_QUALITY },

    { "bold",             required_argument, 0, OPT_BOLD },
    { "italic",           required_argument, 0, OPT_ITALIC },
    { "underline",        required_argument, 0, OPT_UNDERLINE },
    { "double-underline", required_argument, 0, OPT_DOUBLE_UNDERLINE },
    { "strike",           required_argument, 0, OPT_STRIKE },
    { "overline",         required_argument, 0, OPT_OVERLINE },
    { "script",           required_argument, 0, OPT_SCRIPT },
    { "attrs-off",        no_argument,       0, OPT_ATTRS_OFF },
    { "colour",           required_argument, 0, OPT_COLOUR },
    { "color",            required_argument, 0, OPT_COLOUR },

    { "lpi",              required_argument, 0, OPT_LPI },
    { "page-lines",       required_argument, 0, OPT_PAGE_LINES },
    { "margins",          required_argument, 0, OPT_MARGINS },

    { "lnm",              required_argument, 0, OPT_LNM },
    { "crnlm",            required_argument, 0, OPT_CRNLM },
    { "autowrap",         required_argument, 0, OPT_AUTOWRAP },
    { "unidirectional",   required_argument, 0, OPT_UNIDIRECTIONAL },

    { "charset",          required_argument, 0, OPT_CHARSET },
    { "designate",        required_argument, 0, OPT_DESIGNATE },
    { "designate96",      required_argument, 0, OPT_DESIGNATE96 },
    { "ls0",              no_argument,       0, OPT_LS0 },
    { "ls1",              no_argument,       0, OPT_LS1 },
    { "ls1r",             no_argument,       0, OPT_LS1R },
    { "ss2",              no_argument,       0, OPT_SS2 },
    { "ss3",              no_argument,       0, OPT_SS3 },

    { "raw",              required_argument, 0, OPT_RAW },
    { "text",             required_argument, 0, OPT_TEXT },
    { "crlf",             no_argument,       0, OPT_CRLF },

    { "output",           required_argument, 0, 'o' },
    { "help",             no_argument,       0, 'h' },
    { "version",          no_argument,       0, 'V' },
    { 0, 0, 0, 0 }
};

static void usage(FILE *fp)
{
    fprintf(fp,
"Usage: %s [OPTIONS...]\n"
"\n"
"Emit DEC PPL2 control sequences (DEC LA75 Plus in DEC mode) to stdout\n"
"(or to FILE). Each option is processed in command-line order, so the\n"
"byte sequence reflects the order you specify.\n"
"\n"
"General:\n"
"  -o, --output FILE        write output to FILE instead of stdout\n"
"  -i, --init  / --reset    DECSTR soft reset; also leaves X24E emulation\n"
"  --ris                    RIS full reset (ESC c)\n"
"  --protocol dec|ibm       ROCS (ESC %% @) / SOCS (ESC %% =)\n"
"  --crlf                   copy stdin to output, turning LF into CR LF\n"
"  -h, --help               this help\n"
"  -V, --version            print version\n"
"\n"
"Control bytes:\n"
"  --bell --bs --ht --lf --vt --ff --cr\n"
"\n"
"Pitch and quality:\n"
"  --cpi 10|12|13|15|16|17|18   13 = 13.2, 16 = 16.5 (132 col), 17 = 17.1\n"
"  --expanded CPI           double-width pitch for CPI (10 -> 5 cpi, ...)\n"
"  --pitch PS (0..15)       raw DECSHORP parameter\n"
"  --quality draft|lq|nlq   DECDEN\n"
"\n"
"Style (SGR):\n"
"  --bold on|off            --italic on|off        --underline on|off\n"
"  --double-underline on|off  --strike on|off      --overline on|off\n"
"  --script super|sub|none  --attrs-off\n"
"  --colour NAME            SGR 30-36, colour ribbon: black|red|green|\n"
"                           yellow|blue|magenta|cyan (alias --color)\n"
"\n"
"Page:\n"
"  --lpi 2|3|4|6|8|12       DECVERP\n"
"  --page-lines N (1..255)  DECSLPP\n"
"  --margins L,R            DECSLRM: columns from 1 at the current pitch,\n"
"                           0 = unchanged; reset by every pitch change\n"
"\n"
"Modes:\n"
"  --lnm on|off             LF also returns the carriage\n"
"  --crnlm on|off           CR also feeds a line\n"
"  --autowrap on|off        --unidirectional on|off\n"
"\n"
"Character sets:\n"
"  --charset NAME           ISO 8859 set into G1 and GR (ISO-8859-1, -2,\n"
"                           -5, -7, -8, -9; -2 and -5 need a cartridge)\n"
"  --designate G,FINAL      94-char set into G0..G3 (B ASCII, 0 DEC Special\n"
"                           Graphics, > DEC Technical, %%5 DEC Supplemental)\n"
"  --designate96 G,FINAL    96-char set into G1..G3 (A ISO Latin-1, ...)\n"
"  --ls0 | --ls1 | --ls1r | --ss2 | --ss3\n"
"\n"
"Misc:\n"
"  --text \"STRING\"          emit STRING as-is\n"
"  --raw HEX                emit raw bytes (e.g. --raw 1b5b2170 or '1B 5B 21 70')\n"
"\n"
"Examples:\n"
"  %s --init --italic on --text Hello --italic off --cr --lf\n"
"  %s --init --charset ISO-8859-1 --cpi 12 --crlf --ff < notes.txt > /dev/lp0\n",
        PROG_NAME, PROG_NAME, PROG_NAME);
}

int main(int argc, char **argv)
{
    out = stdout;
    dm_set_progname(PROG_NAME);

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
            case OPT_INIT: dec_soft_reset(out); break;
            case OPT_RIS:  dec_ris(out); break;
            case OPT_PROTOCOL:
                if (strcmp(optarg, "dec") == 0)      dec_rocs(out);
                else if (strcmp(optarg, "ibm") == 0) dec_socs(out);
                else die("--protocol: expected 'dec' or 'ibm', got '%s'", optarg);
                break;

            case OPT_BELL: dec_bell(out); break;
            case OPT_BS:   dec_bs(out); break;
            case OPT_HT:   dec_ht(out); break;
            case OPT_LF:   dec_lf(out); break;
            case OPT_VT:   dec_vt(out); break;
            case OPT_FF:   dec_ff(out); break;
            case OPT_CR:   dec_cr(out); break;

            case OPT_CPI: {
                int cpi = (int)parse_long(optarg, 1, 99, "--cpi");
                if (dec_cpi(out, cpi) < 0)
                    die("--cpi: expected 10, 12, 13, 15, 16, 17 or 18 (got %d)", cpi);
                break;
            }
            case OPT_EXPANDED: {
                int cpi = (int)parse_long(optarg, 1, 99, "--expanded");
                if (dec_cpi_expanded(out, cpi) < 0)
                    die("--expanded: expected 10, 12, 13, 15, 16, 17 or 18 (got %d)", cpi);
                break;
            }
            case OPT_PITCH:
                dec_pitch(out, (int)parse_long(optarg, 0, 15, "--pitch"));
                break;
            case OPT_QUALITY: {
                int q = dec_quality_from_name(optarg);
                if (q < 0) die("--quality: expected draft|lq|nlq, got '%s'", optarg);
                dec_density(out, q);
                break;
            }

            case OPT_BOLD:      dec_bold(out, parse_on_off(optarg, "--bold")); break;
            case OPT_ITALIC:    dec_italic(out, parse_on_off(optarg, "--italic")); break;
            case OPT_UNDERLINE: dec_underline(out, parse_on_off(optarg, "--underline")); break;
            case OPT_DOUBLE_UNDERLINE:
                dec_double_underline(out, parse_on_off(optarg, "--double-underline"));
                break;
            case OPT_STRIKE:    dec_strike(out, parse_on_off(optarg, "--strike")); break;
            case OPT_OVERLINE:  dec_overline(out, parse_on_off(optarg, "--overline")); break;
            case OPT_SCRIPT: {
                int s = dec_script_from_name(optarg);
                if (s < 0) die("--script: expected super|sub|none, got '%s'", optarg);
                dec_script(out, s);
                break;
            }
            case OPT_ATTRS_OFF: dec_attrs_off(out); break;
            case OPT_COLOUR: {
                int col = dec_colour_from_name(optarg);
                if (col < 0) die("--colour: expected black|red|green|yellow|blue|magenta|cyan, got '%s'", optarg);
                dec_colour(out, col);
                break;
            }

            case OPT_LPI: {
                int lpi = (int)parse_long(optarg, 1, 99, "--lpi");
                if (dec_lpi(out, lpi) < 0)
                    die("--lpi: expected 2, 3, 4, 6, 8 or 12 (got %d)", lpi);
                break;
            }
            case OPT_PAGE_LINES:
                dec_page_lines(out, (int)parse_long(optarg, 1, 255, "--page-lines"));
                break;
            case OPT_MARGINS: cmd_margins(optarg); break;

            case OPT_LNM:   dec_lnm(out, parse_on_off(optarg, "--lnm")); break;
            case OPT_CRNLM: dec_crnlm(out, parse_on_off(optarg, "--crnlm")); break;
            case OPT_AUTOWRAP:
                dec_autowrap(out, parse_on_off(optarg, "--autowrap"));
                break;
            case OPT_UNIDIRECTIONAL:
                dec_unidirectional(out, parse_on_off(optarg, "--unidirectional"));
                break;

            case OPT_CHARSET:     cmd_charset(optarg); break;
            case OPT_DESIGNATE:   cmd_designate(optarg, 0); break;
            case OPT_DESIGNATE96: cmd_designate(optarg, 1); break;
            case OPT_LS0:  dec_ls0(out); break;
            case OPT_LS1:  dec_ls1(out); break;
            case OPT_LS1R: dec_ls1r(out); break;
            case OPT_SS2:  dec_ss2(out); break;
            case OPT_SS3:  dec_ss3(out); break;

            case OPT_RAW:  cmd_raw(optarg); break;
            case OPT_TEXT: dm_text(out, optarg); break;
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

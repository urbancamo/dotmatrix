/*
 * dm_io - byte output layer shared by every dotmatrix utility.
 *
 * See dm_io.h for the public API.
 */

#define _POSIX_C_SOURCE 200809L

#include "dm_io.h"

#include <errno.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

static const char *progname = "dotmatrix";

void dm_set_progname(const char *name)
{
    if (name && *name) progname = name;
}

void dm_die(const char *fmt, ...)
{
    va_list ap;
    fprintf(stderr, "%s: ", progname);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    exit(2);
}

/* ----- byte primitives ----- */

void dm_emit(FILE *out, const unsigned char *bytes, size_t n)
{
    if (n == 0) return;
    if (fwrite(bytes, 1, n, out) != n)
        dm_die("write failed: %s", strerror(errno));
}

void dm_emit1(FILE *out, unsigned char b) { dm_emit(out, &b, 1); }

void dm_emit2(FILE *out, unsigned char a, unsigned char b)
{
    unsigned char buf[2] = { a, b };
    dm_emit(out, buf, 2);
}

void dm_emit3(FILE *out, unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char buf[3] = { a, b, c };
    dm_emit(out, buf, 3);
}

void dm_emit_esc_word(FILE *out, unsigned char cmd, long value)
{
    unsigned char buf[4];
    buf[0] = DM_ESC;
    buf[1] = cmd;
    buf[2] = (unsigned char)(value & 0xFF);
    buf[3] = (unsigned char)((value >> 8) & 0xFF);
    dm_emit(out, buf, sizeof buf);
}

void dm_text(FILE *out, const char *s)
{
    if (s) dm_emit(out, (const unsigned char *)s, strlen(s));
}

void dm_textn(FILE *out, const char *s, size_t n)
{
    if (s && n) dm_emit(out, (const unsigned char *)s, n);
}

void dm_textn_crlf(FILE *out, const char *s, size_t n, int *last)
{
    size_t start = 0;
    for (size_t i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == '\n' && *last != '\r') {
            dm_emit(out, (const unsigned char *)s + start, i - start);
            dm_emit1(out, '\r');
            start = i;
        }
        *last = c;
    }
    dm_emit(out, (const unsigned char *)s + start, n - start);
}

/*
 * dm_io - byte output layer shared by every dotmatrix utility.
 *
 * The protocol modules (escp_codes, ibm_codes, dec_codes) and the CLI
 * front ends all write through these primitives, so write-error handling
 * and error-message formatting live in one place.
 *
 * All functions write to a caller-supplied FILE *. On write failure
 * the module prints an error to stderr and calls exit(2); callers do
 * not need to check return values.
 */

#ifndef DM_IO_H
#define DM_IO_H

#include <stdio.h>
#include <stddef.h>

#define DM_ESC 0x1B

/* Override the program name used in error messages. Default: "dotmatrix". */
void dm_set_progname(const char *name);

/* Print "progname: <message>" to stderr and exit(2). */
void dm_die(const char *fmt, ...);

/* ----- byte primitives ----- */
void dm_emit(FILE *out, const unsigned char *bytes, size_t n);
void dm_emit1(FILE *out, unsigned char b);
void dm_emit2(FILE *out, unsigned char a, unsigned char b);
void dm_emit3(FILE *out, unsigned char a, unsigned char b, unsigned char c);

/* ESC cmd nL nH: a command with a 16-bit little-endian argument, common
 * to Epson ESC/P (ESC $, ESC \) and IBM Proprinter. */
void dm_emit_esc_word(FILE *out, unsigned char cmd, long value);

/* Plain text passthrough. */
void dm_text(FILE *out, const char *s);
void dm_textn(FILE *out, const char *s, size_t n);
/* Write n bytes of text, turning each bare LF into CR LF. *last holds
 * the previous byte written (initialise to 0) so a CR LF split across
 * calls is not doubled. Only for text: never pass escape sequences. */
void dm_textn_crlf(FILE *out, const char *s, size_t n, int *last);

#endif /* DM_IO_H */

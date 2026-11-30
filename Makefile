# Portable POSIX Makefile for the dotmatrix utilities:
# escp, escpmd, ibmpp, ibmppmd, decpp and decppmd.
#
# Tested on macOS (clang), Linux (gcc/clang), FreeBSD and OpenBSD.
# Uses only features defined by POSIX.1-2008, so it works with both BSD
# make and GNU make.

PROGS      = escp escpmd ibmpp ibmppmd decpp decppmd
SRCDIR     = src
VENDORDIR  = src/vendor
BINDIR     = bin
TESTDIR    = tests
DOCDIR     = docs

CC        ?= cc
CFLAGS    ?= -O2
WARNINGS   = -Wall -Wextra -Wpedantic -Wshadow -Wstrict-prototypes
STD        = -std=c99
CPPFLAGS  ?=
LDFLAGS   ?=

# iconv(3) is in libc on Linux (glibc and musl) but a separate library on
# macOS/FreeBSD/NetBSD/OpenBSD, so link -liconv everywhere except Linux.
# Make has no portable way to run uname (macOS's GNU make 3.81 lacks !=,
# BSD make lacks $(shell)), so the link command's shell does it through
# this command substitution. Override it on the command line if needed:
#     make ICONV_LIBS=""          # iconv in libc
#     make ICONV_LIBS=-liconv     # e.g. GNU libiconv on Linux
ICONV_LIBS ?= `test "$$(uname -s)" = Linux || echo -liconv`

PREFIX    ?= /usr/local
BINPREFIX ?= $(PREFIX)/bin
MANPREFIX ?= $(PREFIX)/share/man/man1

CORE_OBJ   = $(SRCDIR)/dm_io.o
ESCP_CODES_OBJ = $(SRCDIR)/escp_codes.o
ESCP_OBJ   = $(SRCDIR)/escp.o
MD4C_OBJ   = $(VENDORDIR)/md4c/md4c.o
MDMAIN_OBJ = $(SRCDIR)/md_main.o
MD_ESCP_OBJ = $(SRCDIR)/md_escp.o
MD_IBM_OBJ  = $(SRCDIR)/md_ibm.o
MD_DEC_OBJ  = $(SRCDIR)/md_dec.o
IBM_OBJ    = $(SRCDIR)/ibm_codes.o
IBMPP_OBJ  = $(SRCDIR)/ibmpp.o
DEC_OBJ    = $(SRCDIR)/dec_codes.o
DECPP_OBJ  = $(SRCDIR)/decpp.o

all: $(BINDIR)/escp $(BINDIR)/escpmd $(BINDIR)/ibmpp $(BINDIR)/ibmppmd $(BINDIR)/decpp $(BINDIR)/decppmd

$(BINDIR)/escp: $(ESCP_OBJ) $(ESCP_CODES_OBJ) $(CORE_OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(ESCP_OBJ) $(ESCP_CODES_OBJ) $(CORE_OBJ)

$(BINDIR)/escpmd: $(MDMAIN_OBJ) $(MD_ESCP_OBJ) $(ESCP_CODES_OBJ) $(CORE_OBJ) $(MD4C_OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(MDMAIN_OBJ) $(MD_ESCP_OBJ) $(ESCP_CODES_OBJ) $(CORE_OBJ) $(MD4C_OBJ) $(ICONV_LIBS)

$(BINDIR)/ibmpp: $(IBMPP_OBJ) $(IBM_OBJ) $(CORE_OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(IBMPP_OBJ) $(IBM_OBJ) $(CORE_OBJ)

$(BINDIR)/ibmppmd: $(MDMAIN_OBJ) $(MD_IBM_OBJ) $(IBM_OBJ) $(CORE_OBJ) $(MD4C_OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(MDMAIN_OBJ) $(MD_IBM_OBJ) $(IBM_OBJ) $(CORE_OBJ) $(MD4C_OBJ) $(ICONV_LIBS)

$(BINDIR)/decpp: $(DECPP_OBJ) $(DEC_OBJ) $(CORE_OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(DECPP_OBJ) $(DEC_OBJ) $(CORE_OBJ)

$(BINDIR)/decppmd: $(MDMAIN_OBJ) $(MD_DEC_OBJ) $(DEC_OBJ) $(CORE_OBJ) $(MD4C_OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(MDMAIN_OBJ) $(MD_DEC_OBJ) $(DEC_OBJ) $(CORE_OBJ) $(MD4C_OBJ) $(ICONV_LIBS)

$(SRCDIR)/escp.o: $(SRCDIR)/escp.c $(SRCDIR)/escp_codes.h $(SRCDIR)/dm_io.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/escp.c

$(SRCDIR)/dm_io.o: $(SRCDIR)/dm_io.c $(SRCDIR)/dm_io.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/dm_io.c

$(SRCDIR)/escp_codes.o: $(SRCDIR)/escp_codes.c $(SRCDIR)/escp_codes.h $(SRCDIR)/dm_io.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/escp_codes.c

$(SRCDIR)/ibm_codes.o: $(SRCDIR)/ibm_codes.c $(SRCDIR)/ibm_codes.h $(SRCDIR)/dm_io.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/ibm_codes.c

$(SRCDIR)/ibmpp.o: $(SRCDIR)/ibmpp.c $(SRCDIR)/ibm_codes.h $(SRCDIR)/dm_io.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/ibmpp.c

$(SRCDIR)/dec_codes.o: $(SRCDIR)/dec_codes.c $(SRCDIR)/dec_codes.h $(SRCDIR)/dm_io.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/dec_codes.c

$(SRCDIR)/decpp.o: $(SRCDIR)/decpp.c $(SRCDIR)/dec_codes.h $(SRCDIR)/dm_io.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/decpp.c

$(SRCDIR)/md_escp.o: $(SRCDIR)/md_escp.c $(SRCDIR)/md_printer.h $(SRCDIR)/escp_codes.h $(SRCDIR)/dm_io.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/md_escp.c

$(SRCDIR)/md_ibm.o: $(SRCDIR)/md_ibm.c $(SRCDIR)/md_printer.h $(SRCDIR)/ibm_codes.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/md_ibm.c

$(SRCDIR)/md_dec.o: $(SRCDIR)/md_dec.c $(SRCDIR)/md_printer.h $(SRCDIR)/dec_codes.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(SRCDIR)/md_dec.c

$(SRCDIR)/md_main.o: $(SRCDIR)/md_main.c $(SRCDIR)/md_printer.h $(SRCDIR)/dm_io.h $(VENDORDIR)/md4c/md4c.h
	$(CC) $(STD) $(WARNINGS) $(CPPFLAGS) $(CFLAGS) -I$(VENDORDIR)/md4c -c -o $@ $(SRCDIR)/md_main.c

# md4c is vendored upstream code: compile without our strict warnings.
$(VENDORDIR)/md4c/md4c.o: $(VENDORDIR)/md4c/md4c.c $(VENDORDIR)/md4c/md4c.h
	$(CC) $(STD) $(CPPFLAGS) $(CFLAGS) -c -o $@ $(VENDORDIR)/md4c/md4c.c

$(BINDIR):
	mkdir -p $(BINDIR)

clean:
	rm -f $(SRCDIR)/*.o $(VENDORDIR)/md4c/*.o
	rm -rf $(BINDIR)
	rm -f $(TESTDIR)/*.actual $(TESTDIR)/*.tmp
	rm -f $(TESTDIR)/md-cases/*.actual $(TESTDIR)/md-cases/*.tmp
	rm -f $(TESTDIR)/ibmmd-cases/*.actual $(TESTDIR)/ibmmd-cases/*.tmp
	rm -f $(TESTDIR)/decmd-cases/*.actual $(TESTDIR)/decmd-cases/*.tmp

test: $(BINDIR)/escp $(BINDIR)/escpmd $(BINDIR)/ibmpp $(BINDIR)/ibmppmd $(BINDIR)/decpp $(BINDIR)/decppmd
	@cd $(TESTDIR) && ESCP=../$(BINDIR)/escp sh ./run.sh
	@cd $(TESTDIR) && ESCPMD=../$(BINDIR)/escpmd sh ./run-md.sh
	@cd $(TESTDIR) && ESCP=../$(BINDIR)/ibmpp CASES_FILE=ibm-cases.txt sh ./run.sh
	@cd $(TESTDIR) && ESCPMD=../$(BINDIR)/ibmppmd CASE_DIR=ibmmd-cases NL=0d0a sh ./run-md.sh
	@cd $(TESTDIR) && ESCP=../$(BINDIR)/decpp CASES_FILE=dec-cases.txt INIT_HEX=1b5b2170 sh ./run.sh
	@cd $(TESTDIR) && ESCPMD=../$(BINDIR)/decppmd CASE_DIR=decmd-cases NL=0d0a sh ./run-md.sh
	@cd $(TESTDIR) && sh ./run-sixel.sh

# Regenerate the plain-text (.txt) companions of the md-cases fixtures.
txt:
	@cd $(TESTDIR) && sh ./gen-txt.sh

install: $(BINDIR)/escp $(BINDIR)/escpmd $(BINDIR)/ibmpp $(BINDIR)/ibmppmd $(BINDIR)/decpp $(BINDIR)/decppmd \
		$(DOCDIR)/escp.1 $(DOCDIR)/escpmd.1 $(DOCDIR)/ibmpp.1 $(DOCDIR)/ibmppmd.1 \
		$(DOCDIR)/decpp.1 $(DOCDIR)/decppmd.1
	mkdir -p $(DESTDIR)$(BINPREFIX) $(DESTDIR)$(MANPREFIX)
	cp $(BINDIR)/escp   $(DESTDIR)$(BINPREFIX)/escp
	cp $(BINDIR)/escpmd $(DESTDIR)$(BINPREFIX)/escpmd
	cp $(BINDIR)/ibmpp  $(DESTDIR)$(BINPREFIX)/ibmpp
	cp $(BINDIR)/ibmppmd $(DESTDIR)$(BINPREFIX)/ibmppmd
	cp $(BINDIR)/decpp   $(DESTDIR)$(BINPREFIX)/decpp
	cp $(BINDIR)/decppmd $(DESTDIR)$(BINPREFIX)/decppmd
	chmod 755 $(DESTDIR)$(BINPREFIX)/escp $(DESTDIR)$(BINPREFIX)/escpmd $(DESTDIR)$(BINPREFIX)/ibmpp $(DESTDIR)$(BINPREFIX)/ibmppmd \
	      $(DESTDIR)$(BINPREFIX)/decpp $(DESTDIR)$(BINPREFIX)/decppmd
	cp $(DOCDIR)/escp.1   $(DESTDIR)$(MANPREFIX)/escp.1
	cp $(DOCDIR)/escpmd.1 $(DESTDIR)$(MANPREFIX)/escpmd.1
	cp $(DOCDIR)/ibmpp.1   $(DESTDIR)$(MANPREFIX)/ibmpp.1
	cp $(DOCDIR)/ibmppmd.1 $(DESTDIR)$(MANPREFIX)/ibmppmd.1
	cp $(DOCDIR)/decpp.1   $(DESTDIR)$(MANPREFIX)/decpp.1
	cp $(DOCDIR)/decppmd.1 $(DESTDIR)$(MANPREFIX)/decppmd.1
	chmod 644 $(DESTDIR)$(MANPREFIX)/escp.1 $(DESTDIR)$(MANPREFIX)/escpmd.1 \
	      $(DESTDIR)$(MANPREFIX)/ibmpp.1 $(DESTDIR)$(MANPREFIX)/ibmppmd.1 \
	      $(DESTDIR)$(MANPREFIX)/decpp.1 $(DESTDIR)$(MANPREFIX)/decppmd.1

uninstall:
	rm -f $(DESTDIR)$(BINPREFIX)/escp   $(DESTDIR)$(BINPREFIX)/escpmd
	rm -f $(DESTDIR)$(BINPREFIX)/ibmpp $(DESTDIR)$(BINPREFIX)/ibmppmd
	rm -f $(DESTDIR)$(MANPREFIX)/escp.1 $(DESTDIR)$(MANPREFIX)/escpmd.1
	rm -f $(DESTDIR)$(MANPREFIX)/ibmpp.1 $(DESTDIR)$(MANPREFIX)/ibmppmd.1
	rm -f $(DESTDIR)$(BINPREFIX)/decpp $(DESTDIR)$(BINPREFIX)/decppmd
	rm -f $(DESTDIR)$(MANPREFIX)/decpp.1 $(DESTDIR)$(MANPREFIX)/decppmd.1

.PHONY: all clean test txt install uninstall

#!/bin/sh
# Diagnose text printing lower after an attribute change on the LA75 Plus.
#
# decppmd renders **[link](x), more text** as
#     SGR 1, SGR 21, "link", SGR 24, "more text", SGR 22, "after"
# and "after" was seen printed about 3 mm below the bold text. Each line
# below isolates one combination: note the numbers of the lines where
# the text after the attribute (or any part of the line) is not level
# with "before".
#
# Usage:
#     sh tests/dec-baseline-test.sh > /dev/lp0          # letter quality
#     sh tests/dec-baseline-test.sh draft > /dev/lp0    # draft quality

set -eu

q=${1:-lq}
case $q in
    lq)    den=2 ;;
    draft) den=1 ;;
    nlq)   den=3 ;;
    *) printf 'usage: %s [lq|draft|nlq]\n' "$0" >&2; exit 2 ;;
esac

e=$(printf '\033')
line() { printf '%s\r\n\r\n' "$*"; }        # blank line between tests

printf '\033[!p\033[0m\033[20l\033[?40l\033[1w\033[1z\033[%d"z' "$den"
line "Baseline test, quality $q. Note any line not printed level."
line " 1 before ${e}[1mBOLD${e}[22m after"
line " 2 before ${e}[4mUNDERLINE${e}[24m after"
line " 3 before ${e}[21mDOUBLE${e}[24m after"
line " 4 before ${e}[1mBOLD ${e}[21mDOUBLE${e}[24m bold${e}[22m after   <- decppmd's pattern"
line " 5 before ${e}[1mBOLD ${e}[4mUNDERLINE${e}[24m bold${e}[22m after"
line " 6 before ${e}[1mBOLD ${e}[21mDOUBLE${e}[22m double${e}[24m after"
line " 7 before ${e}[1m${e}[21mBOLD DOUBLE${e}[0m after"
line " 8 before ${e}[21mDOUBLE${e}[24m after ${e}[1mBOLD${e}[22m after"
line " 9 before ${e}[3mSLANT ${e}[21mDOUBLE${e}[24m slant${e}[23m after"
line "10 before ${e}[1mBOLD ${e}[3mSLANT${e}[23m bold${e}[22m after"
line "11 ${e}[1m${e}[21mChapter 1${e}[24m, Installing the Printer${e}[22m describes how to unpack"
printf '\f'

#!/bin/sh
# Print an image in DEC sixel graphics on the LA75 Plus (180 dpi, one
# image pixel per dot).
#
# Usage:
#     sh tests/dec-sixel-image.sh > /dev/lp0              # the test card
#     sh tests/dec-sixel-image.sh photo.jpg > /dev/lp0    # any image, 6 in wide
#     WIDTH=4 sh tests/dec-sixel-image.sh photo.jpg | lp -d la75 -o raw
#     COLOUR=1 sh tests/dec-sixel-image.sh photo.jpg > /dev/lp0   # colour ribbon
#
# With no argument it prints tests/images/testcard.pbm, a 6 x 4 in card
# with circles, 1-8 dot lines, solid shapes, text and dithered gradients;
# no other tools are needed. Any other image is converted with ImageMagick
# (magick): scaled to WIDTH inches (default 6, at most 8), turned to grey
# and Floyd-Steinberg dithered to black and white. With COLOUR=1 (or
# COLOR=1) it is dithered onto the 8-colour palette instead (white,
# black, red, green, blue, yellow, magenta, cyan) and printed with
# DECGCI colour sixels; that needs an image argument and the colour
# ribbon (LA75R-KC).
#
# The sixels are 1/180 in square (Pn3 4 decipoints, DECGRA 1:1); see
# tools/pbm2sixel.py and tests/dec-sixeltest.py. The page starts with
# DECSTR, so the printer may start in either mode, and ends with a form
# feed.

set -eu

here=$(cd "$(dirname "$0")" && pwd)
P2S="python3 $here/../tools/pbm2sixel.py"

say() { printf '%s\r\n' "$*"; }

colour=${COLOUR:-${COLOR:-0}}
if [ "$colour" = 1 ] && [ $# -eq 0 ]; then
    printf 'FATAL: COLOUR=1 needs an image to print\n' >&2
    exit 2
fi

if [ $# -eq 0 ]; then
    name="test card (tests/images/testcard.pbm)"
    pbm() { cat "$here/images/testcard.pbm"; }
else
    [ -r "$1" ] || { printf 'FATAL: cannot read %s\n' "$1" >&2; exit 2; }
    command -v magick >/dev/null 2>&1 ||
        { printf 'FATAL: converting %s needs ImageMagick (magick)\n' "$1" >&2; exit 2; }
    width=${WIDTH:-6}
    dots=$(awk -v w="$width" 'BEGIN { d = int(w * 180 + 0.5); if (d < 1 || d > 1440) exit 1; print d }') ||
        { printf 'FATAL: WIDTH must be more than 0 and at most 8 inches\n' >&2; exit 2; }
    name="$(basename "$1"), $width in wide"
    if [ "$colour" = 1 ]; then
        name="$name, colour"
        # -remap onto an 8-pixel image of the palette dithers to exactly
        # the colours pbm2sixel --colour maps to.
        pbm() {
            magick xc:white xc:black xc:red xc:lime xc:blue xc:yellow \
                xc:magenta xc:cyan +append "$pal"
            magick "$1[0]" -background white -alpha remove -resize "${dots}x" \
                -dither FloydSteinberg -remap "$pal" ppm:-
        }
        P2S="$P2S --colour"
    else
        # -remap pattern:gray50 dithers to exactly black and white.
        pbm() {
            magick "$1[0]" -background white -alpha remove -resize "${dots}x" \
                -colorspace gray -dither FloydSteinberg -remap pattern:gray50 \
                -type bilevel pbm:-
        }
    fi
fi

tmp=$(mktemp)
pal=$(mktemp).ppm
trap 'rm -f "$tmp" "$pal"' EXIT
pbm "$@" > "$tmp"
size=$(head -n 2 "$tmp" | tail -n 1 | sed 's/ / x /')   # PBM/PPM width height

{
    printf '\033[!p'                       # DECSTR: DEC mode, known state
    say "DEC sixel image: $name"
    say "$size dots at 180 dpi"
    say
    $P2S "$tmp"
    printf '\r\n'
    say "End of image."
    printf '\f'
}

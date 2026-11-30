# Colour on the DEC LA75 Plus (DEC PPL2)

With the colour ribbon (LA75R-KC) installed, the LA75 Plus prints in
colour. `decpp`, `decppmd` and the sixel image tools support it.

The design and the manual references are in
[requirements/la75-colour/implementation-plan.md](../requirements/la75-colour/implementation-plan.md).
The command table is in [dec-commands.md](dec-commands.md) section 5.

## What it does

- **`decppmd --colour`** (alias `--color`): links print in blue, H1 in
  red, H2 in green and H3 in magenta, so H1 and H2 no longer look the
  same. A link inside a heading prints blue, then the heading's colour
  comes back. Without the flag the output is byte-identical to the
  output without colour support. `escpmd` and `ibmppmd` reject the flag.
- **`decpp --colour NAME`** selects black, red, green, yellow, blue,
  magenta or cyan.
- **Colour images:** `tools/pbm2sixel.py --colour` reads a colour image
  (PPM) and prints it with the printer's 8-colour sixel palette (`DECGCI`).
  Passes print light colours first, so black does not smear into the
  lighter ribbon bands. `COLOUR=1 sh tests/dec-sixel-image.sh photo.jpg`
  converts any picture with ImageMagick, dithered onto that palette.
  Black-and-white output is unchanged.

```sh
decppmd --colour README.md | lp -d la75
decpp --init --colour red --text "Red text" --colour black --cr --lf --ff > /dev/lp0
COLOUR=1 sh tests/dec-sixel-image.sh photo.jpg > /dev/lp0
```

## Text colour is not documented in DEC mode

The LA75 Plus and PPL2 manuals describe colour only for sixel images
(`DECGCI`, PPL2 RM chapter 5), so the image path follows the manual.
For text, the tools use the standard ANSI colour codes, SGR 30–36,
which other DEC colour printers use. They have not yet been confirmed
on the LA75 Plus. If the printer ignores them, only `dec_colour` in
`src/dec_codes.c` needs to change; image colour does not depend on it.

The IBM Proprinter X24E mode documents a text-colour command, `ESC r n`
(LA75 Plus manual, Appendix D), and `ibmpp` already supports it.
`ibmppmd --colour` would be a small follow-up.

## Choices that can be changed

- **Heading colours:** H4–H6 stay black. Blue is kept for links, and
  yellow and cyan are too pale for text on paper. The mapping is set in
  `heading_colour` in `src/md_main.c`.
- **Return to black:** after a coloured section the tools send SGR 30
  (black) rather than SGR 39 (default colour), in case the printer
  only knows 30–37.
- **Links in table cells** are not coloured, matching how tables
  already leave links without an underline.

## Checking on the printer

With the colour ribbon installed, print these and record the results
in [dec-commands.md](dec-commands.md) section 10:

1. `COLOR=1 sh tests/dec-testpage.sh > /dev/lp0`: the colour line,
   the two return-to-black lines (SGR 30 and SGR 39) and the
   `decppmd --colour` sample.
2. `python3 tests/dec-sixeltest.py --color > /dev/lp0`: seven colour
   squares.
3. `COLOUR=1 sh tests/dec-sixel-image.sh some-photo.jpg > /dev/lp0`.

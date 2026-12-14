# Colour on the DEC LA75 Plus (DEC PPL2)

With the colour ribbon (LA75R-KC) installed, the LA75 Plus prints in
colour. `decpp`, `decppmd` and the sixel image tools support it.

The design and the manual references are in
[requirements/la75-colour/implementation-plan.md](../requirements/la75-colour/implementation-plan.md).
The command table is in [dec-commands.md](dec-commands.md) section 5.

## What it does

- **`decppmd --colour`** (alias `--color`): links print in cyan, H1 in
  red, H2 in green and H3 in magenta, so H1 and H2 no longer look the
  same. A link inside a heading prints cyan, then the heading's colour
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

## Text colour in DEC mode

The LA75 Plus and PPL2 manuals describe colour only for sixel images
(`DECGCI`, PPL2 RM chapter 5). For text, the tools use the standard ANSI
colour codes, SGR 30–36, which other DEC colour printers use. These have
been confirmed on an LA75 Plus. Blue is hard to tell from black on
paper, so `decppmd` uses cyan for links.

The IBM Proprinter X24E mode documents a text-colour command, `ESC r n`
(LA75 Plus manual, Appendix D), and `ibmpp` already supports it.
`ibmppmd --colour` would be a small follow-up.

## Choices that can be changed

- **Heading colours:** H4–H6 stay black. Cyan is kept for links, as blue
  looks too much like black on paper, and yellow is too pale for text. The mapping is set in
  `heading_colour` in `src/md_main.c`.
- **Return to black:** after a coloured section the tools send SGR 30
  (black) rather than SGR 39 (default colour), in case the printer
  only knows 30–37.
- **Links in table cells** are not coloured, matching how tables
  already leave links without an underline.

## Checking on the printer

The cartridge has to press in the microswitch on the bottom edge of the
cartridge holder, or everything prints black. With the colour ribbon
installed:

1. `COLOR=1 sh tests/dec-testpage.sh > /dev/lp0`: the colour line,
   the two return-to-black lines (SGR 30 and SGR 39) and the
   `decppmd --colour` sample.
2. `python3 tests/dec-sixeltest.py --color > /dev/lp0`: seven colour
   squares.
3. `COLOUR=1 sh tests/dec-sixel-image.sh some-photo.jpg > /dev/lp0`.

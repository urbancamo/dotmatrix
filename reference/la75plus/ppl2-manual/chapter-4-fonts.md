[← 3 Page Coordinate System](chapter-3-page-coordinate-system.md) · [Contents](README.md) · [5 Sixel Graphics →](chapter-5-sixel-graphics.md)

# 4 Fonts

<a id="page-4-1"></a>

This chapter covers the following topics:

- Character sets, [Section 4.1](#s-4-1)

- Fonts, [Section 4.2](#s-4-2)

- Font repertory, [Section 4.3](#s-4-3)

- Font selection process, [Section 4.4](#s-4-4)

<a id="s-4-1"></a>
## 4.1 Character Sets

A **graphic character set** is a set of coded characters in which each character is specified by an abstract name or names that indicate the general appearance of the character, but are independent of the font or type design. Two graphic character sets are considered different sets even if only one character is different. Each character is given a code in the code table for that graphic character set. For example, the ASCII character set consists of 94 graphic characters. In the ASCII character set, the Exclamation Point is specified as 2/1, the Double Quotation Mark as 2/2, the Number Sign is specified as 2/3, and so on. (See [Section 4.3.3](#s-4-3-3) and [Appendix A](appendix-a-character-sets.md) for further information on supported character sets.)

<a id="s-4-2"></a>
## 4.2 Fonts

A **font** is the visual representation of characters, independent of graphic character sets. The description of a font consists of a single instance of typestyle and density.

For example, the following would comprise a single font:

Courier Letter quality

<a id="page-4-2"></a>

This font could be used for imaging the characters of the ASCII, DEC Supplemental, or other graphic character sets. The graphic character set specifies what character is to be imaged, and the font specifies how that character is to be imaged. A font may support many character sets, but has only one density and typestyle.

Level 2 printers apply algorithms as necessary to provide attributes for emphasis, lining, and so on.

<a id="s-4-3"></a>
## 4.3 Font Repertory

Each instance of a character set in a given combination of style and density is called a **font file**. It contains 94 or 96 character images, called **glyphs**.

The **font repertory** of the device may include font files from the following sources:

- Built-in fonts

See the Programming Supplement for a list of built-in fonts. These fonts are coded as best suited to the internal design of the device.

- Standard font cartridges available for the device.

See [Section 4.3.1](#s-4-3-1) for information on font cartridge font files.

- Font files developed by customers (Download Font — [DECDLD](chapter-7-command-dictionary.md#cmd-decdld))

See [DECDLD](chapter-7-command-dictionary.md#cmd-decdld) in [Chapter 7](chapter-7-command-dictionary.md) for information on downloading font files.

**Note**

To determine whether a particular printer supports [DECDLD](chapter-7-command-dictionary.md#cmd-decdld) (and thus has downloadable fonts capability), refer to the *Digital ANSI- Compliant Printing Protocol Level 2 Programming Supplement*.

Regardless of the source, all font files are selected by specifying typestyle, density, and character set, as described in [Section 4.4](#s-4-4).

<a id="s-4-3-1"></a>
### 4.3.1 Font Cartridges

Font cartridges are used to provide alternate typestyles, alternate character sets, or both for built-in fonts.

In order to provide font files for imaging, a font cartridge supports font assignments to Select Graphic Rendition ([SGR](chapter-7-command-dictionary.md#cmd-sgr)) font selection parameters. These assignments allow the default font assignments to be redefined to a

<a id="page-4-3"></a>

<a id="s-4-3-2"></a>
### 4.3.2 Downloaded Fonts

Each downloaded font file contains information identifying its density and character set, as well as an assignment to a Select Graphic Rendition ([SGR](chapter-7-command-dictionary.md#cmd-sgr)) font selection parameter. This assignment allows the default font assignment to be redefined to a download-dependent value at the time of the download. See Download Font ([DECDLD](chapter-7-command-dictionary.md#cmd-decdld)) in [Chapter 7](chapter-7-command-dictionary.md) for more information on the download process.

**Note**

To determine whether a particular printer supports [DECDLD](chapter-7-command-dictionary.md#cmd-decdld) (and thus has downloadable fonts capability), refer to the *Digital ANSI- Compliant Printing Protocol Level 2 Programming Supplement*.

<a id="s-4-3-3"></a>
### 4.3.3 Supported Character Sets

The printer supports font files with any valid character set designator, including 96-character graphic character sets, whether they are built in, downloaded, or provided with a cartridge. Refer to the the Programming Supplement for the character set repertory provided by the built-in fonts.

Each font file includes a field that represents the designating escape sequence for the character set.

**Note**

This field should represent the actual designating escape sequence. Do not use the User Preference Supplemental Set designator (<) as a downloaded font file character set designator.

See the Select Character Set ([SCS](chapter-7-command-dictionary.md#cmd-scs)) command in [Chapter 7](chapter-7-command-dictionary.md) for further information on character set designating escape sequences. See Download Font ([DECDLD](chapter-7-command-dictionary.md#cmd-decdld)) in [Chapter 7](chapter-7-command-dictionary.md) for further information on downloading.

The printer derives font files to support the National Replacement Character (NRC) sets defined in [Section A.6](appendix-a-character-sets.md#s-a-6). Font files for NRC sets are derived whenever an ASCII font file exists with either a DEC Supplemental or ISO Latin-1 Supplemental font file. If font files for both DEC Supplemental and ISO Latin-1 Supplemental exist, the ISO Latin-1 Supplemental font file is used. In either case, the font files to be paired must be identical in typestyle and density and must come from the same source. For example, both must be

<a id="page-4-4"></a>

The process of combining font files is called **pairing**. Pairing of NRC sets does not increase the number of glyphs; rather, the printer selects characters from two separate font files according to the NRC set definition.

<a id="s-4-4"></a>
## 4.4 Font Selection Process

A font is selected after a series of evaluations and comparisons of each font file in the **font dictionary** (font file repertory) against a set of font selection criteria called the Current Font Definition.

The font file required for character imaging can change every time any of the font selection criteria change.

<a id="s-4-4-1"></a>
### 4.4.1 Font Dictionary

The printer supports a font dictionary, composed of the available font files from the font repertory, and a system to manage them. The font dictionary provides the list of available font files for selection algorithms to work on.

Font files from the built-in fonts (main board ROM) and cartridge fonts are included in the font dictionary. Downline loaded font files are added to the font dictionary on receipt. The font dictionary can also contain fonts created by combining different font files together to construct a font file for a National Replacement Character (NRC) set.

The font dictionary is initialized at startup for built-in fonts. Font cartridges are also detected at startup. Entries from the cartridges take precedence over built-in fonts. If several slots exist, entries from cartridge slot 1 take precedence over entries from cartridge slot 2, and so on. Downline loaded fonts have precedence over all other sources.

<a id="s-4-4-2"></a>
### 4.4.2 Current Font Definition (CFD)

The collection of font selection criteria is referred to as the **Current Font Definition**, or CFD. The CFD consists of the following components:

- Typestyle

- Character set

- Density

The typestyle component is always defined by the active font selection parameter, Select Graphic Rendition ([SGR](chapter-7-command-dictionary.md#cmd-sgr)) 10–19.

<a id="page-4-5"></a>

The character set component is taken from either the GL or GR character set, based on the character code. In either case, the GL and GR sets map to one of the G-sets (G0 . . . G3). The G-sets are associated to a character set as defined by Select Character Set ([SCS](chapter-7-command-dictionary.md#cmd-scs)) or the initial state. If the current G-set is defined as the User Preference Supplemental set, the character set defined by Assign User Preference Supplemental Set ([DECAUPSS](chapter-7-command-dictionary.md#cmd-decaupss)) or the initial state is referenced.

Density is defined by Density Selection ([DECDEN](chapter-7-command-dictionary.md#cmd-decden)).

<a id="s-4-4-3"></a>
### 4.4.3 Font Selection and Fallbacks

The device assigns the current font file based on the following order of priority:

1. Character set (highest)

2. Typestyle

3. Density (lowest)

The device compares each font file in the font dictionary to the CFD, noting the files that satisfy the highest priority attribute. Among multiple files that satisfy equal priority levels, the device selects the files satisfying the next highest level, and so on. If the end result is a list of multiple font files, the device selects one font file according to the order of precedence given in [Section 4.4.1](#s-4-4-1).

For example, if the DEC Technical character set and a cartridge typestyle are requested, and DEC Technical is not available in that cartridge typestyle, the device uses the built-in Courier DEC Technical. If ASCII Orator Draft is requested and only letter quality is available in the Orator typestyle, the device prints ASCII Orator letter quality (LQ).

**Note**

For any additional information on the font selection mechanism for a particular device, refer to the *Digital ANSI-Compliant Printing Protocol Level 2 Programming Supplement*.

If a requested character set is not available at all, the device images the error character for each character from the set. This is known as a **character set fault**.

<a id="page-4-6"></a>

The error character is taken from the ASCII character set. The processing of 2/0 and 7/15 is based on the character set requested, not the fallback character set. For example, if a 96-character graphic character set is requested, 2/0 and 7/15 are imaged as the error character.

<a id="page-5-1"></a>

---

[← 3 Page Coordinate System](chapter-3-page-coordinate-system.md) · [Contents](README.md) · [5 Sixel Graphics →](chapter-5-sixel-graphics.md)

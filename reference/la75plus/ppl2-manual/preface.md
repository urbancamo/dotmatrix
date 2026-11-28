[Contents](README.md) · [1 Protocol Concepts →](chapter-1-protocol-concepts.md)

# Preface

<a id="page-xi"></a>

## Purpose

This document describes the printer functions that comprise level 2 of Digital's ANSI-Compliant Printing Protocol (DEC PPL2). It contains information pertaining to all level 2 printers. Use the *Digital ANSI-Compliant Printing Protocol Level 2 Programming Supplement* to reference information specific to a particular device.

## Organization

This manual contains the following chapters and appendixes.

- [Chapter 1](chapter-1-protocol-concepts.md), Protocol Concepts, provides an overview of the levels of the protocol and describes the relationship to the printing environment.

- [Chapter 2](chapter-2-character-processing.md), Character Processing, describes character processing concepts, character sets, and control function formats.

- [Chapter 3](chapter-3-page-coordinate-system.md), Page Coordinate System, describes the page coordinate system.

- [Chapter 4](chapter-4-fonts.md), Fonts, contains general information on fonts and the font selection process.

- [Chapter 5](chapter-5-sixel-graphics.md), Sixel Graphics, describes sixel graphics commands and concepts.

- [Chapter 6](chapter-6-control-characters.md), Control Characters, describes the C0 and C1 control characters used in DEC PPL2.

- [Chapter 7](chapter-7-command-dictionary.md), Command Dictionary, describes the DEC PPL2 commands and reports, including side effects and error handling.

<a id="page-xii"></a>

## For More Information

This manual is associated with the *Digital ANSI-Compliant Printing Protocol Level 2 Programming Supplement* (referred to in this manual as the Programming Supplement), which supplies information about particular level 2 devices.

The following table lists the titles and order numbers of DEC PPL2 documentation and other Digital ANSI-Compliant Printing Protocol manuals. For ordering information, see ''How to Order Additional Documentation'' at the end of this book.

**Manual Comments Order Number**

*Digital ANSI-Compliant Printing Protocol Level 2* Information relating to all DEC EK–PPLV2–PM *Programming Reference Manual* PPL2 devices *Digital ANSI-Compliant Printing Protocol Level 2* Information specific to particular EK–PPLV2–PS *Programming Supplement* DEC PPL2 devices DEC PPL2 Documentation Kit Set containing both DEC PPL2 EK–PPLV2–DK

manuals

*Digital ANSI-Compliant Printing Protocol Level 3* Information relating to all DEC EK–PPLV3–PM *Programming Reference Manual* PPL3 devices *Digital ANSI-Compliant Printing Protocol Level 3* Information specific to particular EK–PPLV3–PS *Programming Supplement* DEC PPL3 devices DEC PPL3 Documentation Kit Set containing both DEC PPL3 EK–PPLV3–DK

manuals

*Font File Format User's Manual* Technical font file information for EK–CFFFM–UG

use with DEC PPL3 devices

<a id="page-xiii"></a>

## Conventions Used in This Manual

[Table 1](#table-1) shows conventions used in this manual.

<a id="table-1"></a>
**[Table 1](#table-1): Documentation Conventions** ([PDF page xiii](../PPLV2PMB.PDF#page=13))

<a id="page-1-1"></a>

|  |  |  |  |  |
|---|---|---|---|---|
| Control | Characters used in control functions appear in monospaced type. Below each |  |  |  |
| Functions | character is a column/row number that indicates the coded character's position in a standard code table such as the one shown in Figure 2–1 and Figure 2–2. `ESC`<br>`1/11`<br>Both the ASCII character form and the Column/Row form of the control function coding are provided. Note that if a character set other than ASCII is in use on the input device, the input character form is different.<br>Spaces appear between characters in sequences for clarity; they are not part of the format. Space is designated as SP when it is part of the format of a command or sequence. | `#` `2/3` | `6` `3/6` | ASCII character form Column/Row form |
| Ps | The term Ps indicates a selective parameter. See also [Section 2.5.2.1](chapter-2-character-processing.md#s-2-5-2-1) |  |  |  |
| Pn | The term Pn indicates a numeric parameter. See also [Section 2.5.2.1](chapter-2-character-processing.md#s-2-5-2-1) |  |  |  |
| **Boldface text** | Boldface text represents the introduction of a new term. |  |  |  |
| *Italic text* | Italic text indicates items for which the software supplies a value. |  |  |  |

---

[Contents](README.md) · [1 Protocol Concepts →](chapter-1-protocol-concepts.md)

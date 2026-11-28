[← Appendix C: DEC PPL2 Quick Reference](appendix-c-dec-ppl2-quick-reference.md) · [Contents](README.md)

# Appendix D: IBM Proprinter X24E Quick Reference

<a id="page-d-1"></a>

This appendix contains basic information on the Proprinter X24E Emulation commands supported in the LA75 Plus. It also contains the character set code tables supported by the LA75 Plus in Proprinter X24E Emulation mode.

This guide should be used in conjunction with the *Digital Ansi-compliant Printing Protocol Level 2 Programming Reference Manual* and the *Digital Ansi-compliant Printing Protocol Level 2 Programming Supplement*.

Characters used in control functions appear in monospaced type. Table D–1 explains some of the conventions used.

A pair of numbers separated by a slash (/) character indicates Column/Row notation. This notation refers to the location of a character in a standard code table, such as ASCII.

Spaces appear between characters in sequences for clarity; they are not part of the format.

The following conventions are used in the command listings:

<a id="table-d-1"></a>
**Table D–1: Conventions** ([PDF page D–1](../LA75EUG1.pdf#page=141))

<a id="page-d-2"></a>

|  |  |
|---|---|
| `ESC` | Escape (1/11), introduces an escape sequence |
| `n1 n2` | A 2 byte number of data beginning with the next byte, low byte followed by high byte. This number indicates the number of parameters in the Escape Sequence. |
| `Pn` | Numeric parameter, or number of units that specify a distance or quantity pertaining to the escape sequence, control function or control string. |
| `v1 ... vn` | A series of parameters pertaining to the escape sequence, control function or control string. The number of parameters is determined by `n1 n2`. |

<a id="table-d-2"></a>
**Table D–2: Control Characters** ([PDF page D–2](../LA75EUG1.pdf#page=142))

| Control Character | Location in Character Set 1 (A) | in Character Set 2 (B) | Description |
|---|---|---|---|
| `NUL` | 0/0 | 0/0 | Null |
| `BEL` | 0/7 or 8/7 | 0/7 | Beeper |
| `BS` | 0/8 or 8/8 | 0/8 | Backspace |
| `HT` | 0/9 or 8/9 | 0/9 | Horizontal Tab |
| `LF` | 0/10 or 8/10 | 0/10 | Line Feed |
| `VT` | 0/11 or 8/11 | 0/11 | Vertical Tab |
| `FF` | 0/12 or 8/12 | 0/12 | Form Feed |
| `CR` | 0/13 or 8/13 | 0/13 | Carriage Return |
| `SO` | 0/14 or 8/14 | 0/14 | Double Width Printing By Line |
| `SI` | 0/15 or 8/15 | 0/15 | Condensed Printing |
| `DC1` | 1/1 or 9/1 | 1/1 | Select Printer |
| `DC2` | 1/2 or 9/2 | 1/2 | 10 Characters-per-Inch Print |
| `DC3` | 1/3 or 9/3 | 1/3 | Deselect Printer |
| `DC4` | 1/4 or 9/4 | 1/4 | Cancel Double Width Printing By Line |
| `CAN` | 1/8 or 9/8 | 1/8 | Cancel Data |
| `ESC` | 1/11 or 9/11 | 1/11 | Initiate Escape Sequence |
| `SP` | 2/0 or 15/15 | 2/0 or 15/15 | Space |

<a id="table-d-3"></a>
**Table D–3: Terminal Management** ([PDF page D–2](../LA75EUG1.pdf#page=142))

<a id="page-d-3"></a>

| Escape Sequence | Description |
|---|---|
| `ESC ? 5 8 h` | Enter X24E Proprinter mode |
| `ESC ? 5 8 l` | Return to DEC mode |
| `ESC % =` | Enter X24E Proprinter mode |
| `ESC % @` | Return to DEC mode |
| `ESC @` | Reset Printer to X24E Emulation mode |
| `ESC Q $` | Deselect Printer |
| `ESC c` | Reset Printer to DEC mode |

**Table D–3 (Cont.): Terminal Management** ([PDF page D–3](../LA75EUG1.pdf#page=143))

| Escape Sequence | Description |
|---|---|
| `ESC j` | Stop Printing |
| `ESC [ ! p` | Reset Printer to DEC mode |
| `ESC [ K n1 n2 init id P1 P2` | Set Initial Condition |
| `ESC [ T n1 n2 NUL NUL P1 P2` | Code-Page Switching.<br>`Pn1 Pn2` for Code-Page number, most-significant byte first.<br>Code-page 437: U.S.A.<br>Code-page 190: German GS (Same as 437)<br>Code-page 210: Greece<br>Code-page 220: Spain<br>Code-page 850: Multilingual<br>Code-page 857: Turkish<br>Code-page 860: Portugal<br>Code-page 863: Canada-French<br>Code-page 865: Norway<br>Code-page 852: Latin-2 (In optional cartridge)<br>Code-page 866: Cyrillic (In optional cartridge) |

<a id="table-d-4"></a>
**Table D–4: Vertical Form Handling** ([PDF page D–3](../LA75EUG1.pdf#page=143))

<a id="page-d-4"></a>

| Escape Sequence | Description |
|---|---|
| `ESC 0` | 1/8-Inch Line spacing |
| `ESC 1` | 7/72-Inch Line spacing |
| `ESC 2` | Start Text Line spacing |
| `ESC 4` | Set Top of Form |
| `ESC 5 Pn` | Automatic Line Feed<br>`Pn` = any odd number set automatic line feed on `CR`,<br>`Pn` = any even number reset automatic line feed on `CR` |
| `ESC A Pn` | Set Text Line spacing<br>72/Pn lines per inch |
| `ESC B P1 P2 ... Pn NUL` | Set Vertical Tabs |
| `ESC C Pn` | Set Form Length in Lines |
| `ESC C NUL Pn` | Set Form Length in Inches |

**Table D–4 (Cont.): Vertical Form Handling** ([PDF page D–4](../LA75EUG1.pdf#page=144))

| Escape Sequence | Description |
|---|---|
| `ESC N Pn` | Set Automatic Perforation Skip on fanfold paper<br>Pn is the number of lines from bottom of paper to skip |
| `ESC O` | Cancel Automatic Perforation Skip |
| `ESC [` n `n1 n2 P1 P2 P3 P4` | Set Vertical Units<br>`P1 P2` for Text vertical units value,<br>`P3 P4` for Graphic vertical units value |
| `ESC EM Pn` | Sheet Feeder Selection<br>EM = 1/9<br>Pn = 0/0: Eject single sheet and deselect Sheet Feeder<br>Pn = 0/1 or 0/2: Ejects single sheet and select Shhet Feeder |

<a id="table-d-5"></a>
**Table D–5: Horizontal Form Handling and Printing Modes** ([PDF page D–4](../LA75EUG1.pdf#page=144))

<a id="page-d-5"></a>

| Escape Sequence | Description |
|---|---|
| `ESC :` | Set Horizontal Spacing to 12 CPI |
| `ESC - Pn` | Underline Printing<br>Pn = 0/1 (or any odd number) set Underline Printing,<br>Pn = 0/0 (or any even number) cancel Underline Printing |
| `ESC _ Pn` | Overline Printing<br>Pn = 0/1 (or any odd number) set Overline Printing,<br>Pn = 0/0 (or any even number) cancel Overline Printing |
| `ESC [ @ n1 n2 NUL NUL P1 P2` | Double-Wide/Double-High Mode<br>P1 controls line spacing and character height,<br>P2 controls character width |
| `ESC D P1 P2 ... Pn NUL` | Set Horizontal Tabs |
| `ESC E` | Emphasized Printing |
| `ESC F` | Cancel Emphasized Printing |
| `ESC G` | Enter NLQ Printing |
| `ESC H` | Cancel NLQ Printing |

**Table D–5 (Cont.): Horizontal Form Handling and Printing Modes** ([PDF page D–5](../LA75EUG1.pdf#page=145))

<a id="page-d-6"></a>

| Escape Sequence | Description |
|---|---|
| `ESC I Pn` | Select Print Mode<br>Pn = 0/0: Draft, 10 cpi<br>Pn = 0/2: LQ, 10 cpi<br>Pn = 0/3: Proportional, 10 cpi<br>Pn = 0/4: Downloaded Draft, 10 cpi<br>Pn = 0/6: Downloaded LQ, 10 cpi<br>Pn = 0/7: Proportional Downloaded LQ, 10 cpi<br>Pn = 0/8: Draft, 12 cpi<br>Pn = 0/10: LQ, 12 cpi<br>Pn = 0/12: Downloaded Draft, 12 cpi<br>Pn = 0/14: Downloaded LQ, 12 cpi<br>Pn = 1/0: Draft, 17 cpi<br>Pn = 1/2: LQ, 17 cpi<br>Pn = 1/4: Downloaded Draft, 17 cpi<br>Pn = 1/6: Downloaded LQ, 17 cpi |
| `ESC P Pn` | Proportional Printing<br>Pn = 1 set Proportional printing,<br>Pn = 0 disable Proportional printing |
| `ESC R` | Set All Horizontal Tabs to Default |
| `ESC S Pn` | Script Printing<br>Pn = 0/1 (or any odd number) set Subscript Printing,<br>Pn = 0/0 (or any even number) set Superscript Printing |
| `ESC T` | Cancel Script Printing |
| `ESC U Pn` | Bidirectional Printing,<br>Pn = 0 (or any even number) set Bidirectional printing,<br>Pn = 1 (or any odd number) set Unidirectional printing |
| `ESC W Pn` | Continuous Double-Wide Printing<br>`Pn` = any odd number set double-wide printing,<br>`Pn` = any even number reset double-wide printing |
| `ESC X P1 P2` | Set Horizontal Margins<br>P1 is Left Margin, P2 is Right Margin |
| `ESC b` | Select Black Printing |
| `ESC c` | Select Cyan Printing |
| `ESC d P1 P2` | Horizontal Relative Motion Right<br>`P1 P2` for 1/120-inch steps, low byte first |
| `ESC m` | Select Magenta Printing |

**Table D–5 (Cont.): Horizontal Form Handling and Printing Modes** ([PDF page D–6](../LA75EUG1.pdf#page=146))

| Escape Sequence | Description |
|---|---|
| `ESC r Pn` | Select Color Printing<br>Pn = 0/0: Black<br>Pn = 0/1: Magenta<br>Pn = 0/2: Cyan<br>Pn = 0/3: Blue<br>Pn = 0/4: Yellow<br>Pn = 0/5: Red<br>Pn = 0/6: Green |
| `ESC y` | Select Yellow Printing |

<a id="table-d-6"></a>
**Table D–6: Print-Mode Priority Chart** ([PDF page D–6](../LA75EUG1.pdf#page=146))

| Print-Mode Combinations | Resulting Mode<sup>1</sup> |
|---|---|
| Compressed, 12 cpi | 12 cpi |
| Compressed, 12 cpi, LQ | 12 cpi, LQ |
| Compressed, Emphasized | Emphasized |
| Super/Subscript, Block Graphics | Block Graphics with no height change |
| Block Graphics (176-223,244), Overline or Underline | Block Graphics, no Over/Underline |
| Double-High, NLQ | Double-High |

<sup>1</sup> Graphics commands suspend any text printing command. ESC I Pn (Select Print Mode) cancels any existing conflicting combinations.

<a id="table-d-7"></a>
**Table D–7: Graphics Modes** ([PDF page D–6](../LA75EUG1.pdf#page=146))

<a id="page-d-7"></a>

| Escape Sequence | Description |
|---|---|
| `ESC 3 Pn` | Graphics Line spacing, 216/Pn lines per inch |
| `ESC J Pn` | Graphics Variable Line spacing, 216/Pn lines per inch |
| `ESC K n1 n2 v1 ... vn` | Normal-Density Bit-Image Graphics |
| `ESC L n1 n2 v1 ... vn` | Dual-Density Bit-Image Graphics, half-speed |
| `ESC Y n1 n2 v1 ... vn` | Dual-Density Bit-Image Graphics, normal-speed |
| `ESC Z n1 n2 v1 ... vn` | High-Density Bit-Image Graphics |

**Table D–7 (Cont.): Graphics Modes** ([PDF page D–7](../LA75EUG1.pdf#page=147))

| Escape Sequence | Description |
|---|---|
| `ESC [ g n1 n2 v1 ... vn` | High Resolution Graphics First parameter v1 is for Mode |

<a id="table-d-8"></a>
**Table D–8: Alternate Graphics Mode (AGM)** ([PDF page D–7](../LA75EUG1.pdf#page=147))

| Escape Sequence | Description |
|---|---|
| `ESC 3 Pn` | Graphics Line spacing (AGM)<sup>1</sup>, 180/Pn lines per inch |
| `ESC A Pn` | Set Text Line spacing (AGM)<sup>1</sup>, 60/Pn lines per inch |
| `ESC J Pn` | Graphics Variable Line spacing (AGM)<sup>1</sup><br>180/Pn lines per inch |
| `ESC * Mode n1 n2 v1 ... vn` | Select Graphics Mode (AGM)<sup>1</sup><br>60/Pn lines per inch |

<sup>1</sup> Alternate Graphics Mode is set by Set-up.

<a id="table-d-9"></a>
**Table D–9: Character Set Selection** ([PDF page D–7](../LA75EUG1.pdf#page=147))

| Escape Sequence | Description |
|---|---|
| `ESC 6` | Select Character Set 2 (or B) <sup>3</sup> |
| `ESC 7` | Select Character Set 1 (or A) <sup>2</sup> |
| `ESC` n `n1 n2 v1 ... vn` | Select All Character Set <sup>1</sup> |
| `ESC ^` | Print Single Character from All Character Set <sup>1</sup> |

<sup>1</sup> All Character Sets charts are given starting from Figure D–1.

<sup>2</sup> Character Set 1 (or A) is based on the All Character Set with the exception of the following:

- The characters in columns 0, 1, 8, and 9 are not printed.

- The control codes as specified in the second column of Table D–2 are applicable.

<sup>3</sup> Character Set 2 (or B) is based on the All Character Set with the exception of the following:

- The characters in columns 0, and 1 are not printed.

- The control codes as specified in the third column of Table D–2 are applicable.

<a id="page-d-8"></a>

**Table D–9 (Cont.): Character Set Selection** ([PDF page D–8](../LA75EUG1.pdf#page=148))

<a id="page-d-9"></a>

| Escape Sequence | Description |
|---|---|
| `ESC = n1 n2 ID v1 ... vn` | Downloading Printer Characters ID = 2/3 |

<a id="figure-d-1"></a>
**Figure D–1: All Character Set, All Code-pages, Left Side** ([PDF page D–9](../LA75EUG1.pdf#page=149))

**IBM All Character Set (1)**

![Figure D–1: All Character Set, All Code-pages, Left Side](images/page-149-1.png)

**LEGEND GL**

4/1 **Column/Row** 101 **Octal**

**A** 65 **Decimal**

41 **Hex** MLO-004008

<a id="page-d-10"></a>

<a id="figure-d-2"></a>
**Figure D–2: All Character Set, Code-page 437 U.S.A. , Right Side** ([PDF page D–10](../LA75EUG1.pdf#page=150))

**IBM All Character Set (1B)**

![Figure D–2: All Character Set, Code-page 437 U.S.A. , Right Side](images/page-150-1.png)

**LEGEND GR**

12/1 **Column/Row** 301 **Octal** 193 **Decimal**

C1 **Hex** MLO-004009

<a id="page-d-11"></a>

<a id="figure-d-3"></a>
**Figure D–3: All Character Set, Code-page 850 Multilingual, Right Side** ([PDF page D–11](../LA75EUG1.pdf#page=151))

![Figure D–3: All Character Set, Code-page 850 Multilingual, Right Side](images/page-151-1.png)

---

[← Appendix C: DEC PPL2 Quick Reference](appendix-c-dec-ppl2-quick-reference.md) · [Contents](README.md)

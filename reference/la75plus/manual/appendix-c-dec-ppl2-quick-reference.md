[← Appendix B: Printing Control Characters](appendix-b-printing-control-characters.md) · [Contents](README.md) · [Appendix D: IBM Proprinter X24E Quick Reference →](appendix-d-ibm-proprinter-x24e-quick-reference.md)

# Appendix C: DEC PPL2 Quick Reference

<a id="page-c-1"></a>

This appendix contains basic information on the DEC PPL2 commands that are supported in the LA75 Plus. It also contains the character set code tables supported by the LA75 Plus in the DEC PPL2 protocol.

The commands are listed by function in the following order:

Positioning controls Sheet size and margins Type size and spacing, managing implicit cursor motion Font management and attribute selection Tabs Character set selection Reports Miscellaneous

This guide should be used in conjunction with the *Digital Ansi-compliant Printing Protocol Level 2 Programming Reference Manual* and the *Digital Ansi-compliant Printing Protocol Level 2 Programming Supplement*.

Characters used in control functions appear in monospaced type. Table D–1 explains some of the conventions used.

A pair of numbers separated by a slash (/) character indicates Column/Row notation. This notation refers to the location of a character in a standard code table, such as ASCII.

Spaces appear between characters in sequences for clarity; they are not part of the format. Space is designated as `"SP"` when it is part of the format of a command or sequence.

<a id="page-c-2"></a>

The following conventions are used in the command listings:

<a id="table-c-1"></a>
**Table C–1: Conventions** ([PDF page C–2](../LA75EUG1.pdf#page=112))

|  |  |
|---|---|
| `ESC` | Escape (1/11), introduces an escape sequence |
| `CSI` | Control Sequence Introducer (9/11), introduces a control sequence. CSI can also be represented by the equivalent escape sequence `ESC [` (1/11 5/11). |
| `DCS` | Device Control String (9/0), introduces a device control string. DCS can also be represented by the equivalent escape sequence `ESC P` (1/11 5/0). |
| `ST` | String Terminator (9/12) indicates the end of a control string. ST can also be represented by the equivalent escape sequence `ESC \` (1/11 5/12). |
| `Pn` | Numeric parameter, or number of units that specify a distance or quantity pertaining to the escape sequence, control function or control string. |
| `Ps` | Selective parameter, or one which identifies a list of options pertaining to the specific command. If `">"` (3/14) or `"?"` (3/15) occurs at the beginning of a string of parameters, the parameters that follow are Digital private parameters. `">"` or `"?"`, if present, must occur only once at the beginning of the parameter string. |
| `I`n | Intermediate character — component of an escape sequence, control sequence or control string |
| `F` | Final character — component of an escape sequence, control sequence or control string |
| `SP` | Space (2/0) |
| **Note** *Both numeric and selective parameters are interpreted as unsigned decimal* |  |
| *integers, with the most significant digit sent first. For instance, the value 16 is* |  |
| *coded as "16" (3/1 3/6). Leading zeros are allowed but are ignored. Plus and* |  |
| *minus signs are not allowed.* |  |

<a id="table-c-2"></a>
**Table C–2: Positioning Controls** ([PDF page C–2](../LA75EUG1.pdf#page=112))

<a id="page-c-3"></a>

|  |  |  |  |
|---|---|---|---|
| DECCAHT | Clear All Horizontal Tabs | `ESC 2` |  |
| DECCAVT | Clear All Vertical Tabs | `ESC 4` |  |
| DECSHTS | Set Horizontal Tab Stops | `CSI Pn ;...; Pn u` | Pn = tabstop position |
| DECSVTS | Set Vertical Tab Stops | `CSI Pn ;...; Pn v` | Pn = tabstop position |
| DECHTS | Horizontal Tab Set | `ESC 1` |  |

**Table C–2 (Cont.): Positioning Controls** ([PDF page C–3](../LA75EUG1.pdf#page=113))

|  |  |  |  |
|---|---|---|---|
| DECVTS | Vertical Tab Set | `ESC 3` |  |
| HPA | Horizontal Position Absolute | `CSI Pn '` | Pn = position to move to |
| HPR | Horizontal Position Relative | `CSI Pn a` | Pn = number of columns down |
| VPA | Vertical Position Absolute | `CSI Pn d` | Pn = position to move to |
| VPR | Vertical Position Relative | `CSI Pn e` | Pn = number of lines down |

<a id="table-c-3"></a>
**Table C–3: Sheet size and margins** ([PDF page C–3](../LA75EUG1.pdf#page=113))

|  |  |  |  |
|---|---|---|---|
| DECSLPP | Set Lines per Physical Page | `CSI Pn t` | Pn = number of lines per page |
| DECSLRM | Set Left and Right Margins | `CSI Pn1 ; Pn2 s` `CSI Pn1 ; Pn2 " s` | Pn1 = left margin Pn2 = right margin Pn1<sup>4</sup> = origin |
| DECHPWA | Set Page Width Alignment |  | Pn2<sup>4</sup> = paper width |
| DECSTBM | Set Top and Bottom Margins | `CSI Pn1 ; Pn2 r` | Pn1 = top margin Pn2 = bottom margin |

<sup>4</sup> Units are 1/12 inch.

<a id="table-c-4"></a>
**Table C–4: Type size and spacing, managing implicit cursor motion** ([PDF page C–3](../LA75EUG1.pdf#page=113))

<a id="page-c-4"></a>

|  |  |  |  |
|---|---|---|---|
| DECAWM | Autowrap Mode | `CSI ? 7 h` `CSI ? 7 l` | Set autowrap mode Reset autowrap mode |
| DECCRNLM | Carriage Return /New Line Mode | `CSI ? 40 h` `CSI ? 40 l` | CR acts as New Line CR acts as Carriage Return |

**Table C–4 (Cont.): Type size and spacing, managing implicit cursor motion** ([PDF page C–4](../LA75EUG1.pdf#page=114))

|  |  |  |  |  |
|---|---|---|---|---|
| DECSHORP | Set Horizontal Pitch | `CSI Ps w` | Ps = 0: Determined by current font<br>Ps = 1: 10<br>CPI<br>Ps = 2: 12 CPI<br>Ps = 3: 13.2 CPI<br>Ps = 4: 16.5 CPI<br>Ps = 5: 5 CPI<br>Ps = 6: 6 CPI<br>Ps = 7: 6.6 CPI | Ps = 8: 8.25 CPI<br>Ps = 9: 15 CPI<br>Ps = 11: 17.1 CPI<br>Ps = 12: 8.55 CPI<br>Ps = 13: 18 CPI<br>Ps = 14: 9 CPI<br>Ps = 15: 10 CPI |
| DECVERP | Set Vertical Pitch | `CSI Ps z` | Ps = 0: Determined by current font<br>Ps = 1: 6 LPI<br>Ps = 2: 8 LPI<br>Ps = 3: 12 LPI<br>Ps = 4: 2 LPI<br>Ps = 5: 3 LPI<br>Ps = 6: 4 LPI<br>Ps = 21: 4 LPcm<sup>1</sup><br>Ps = 22: 2 LPcm<br>Ps = 23: 1 LPcm<br>Ps = 11–16 and 31–33: same as 1–6 and 21–23 |  |
| LNM | Line Feed/New Line Mode | `CSI 20 h` `CSI 20 l` | LF acts as New Line<br>LF acts as line feed |  |

<sup>1</sup> LPcm = Lines per centimeter

<a id="table-c-5"></a>
**Table C–5: Font management and attribute selection** ([PDF page C–4](../LA75EUG1.pdf#page=114))

<a id="page-c-5"></a>

|  |  |  |  |
|---|---|---|---|
| SGR | Select Graphic Rendition - *Selecting Fonts* | `CSI Ps m` | Ps = 10–16: Built in Typestyle or Downloaded font<br>Ps = 17–19: Cartridge Typestyle or Donloaded font |

**Table C–5 (Cont.): Font management and attribute selection** ([PDF page C–5](../LA75EUG1.pdf#page=115))

|  |  |  |  |
|---|---|---|---|
| SGR | Select Graphic Rendition - *Selecting Attributes* | `CSI Ps m` | Ps = 0: Turn off all attributes<br>Ps = 1: Bold on<br>Ps = 3: Slant on<br>Ps = 4: Underline on<br>Ps = 9: Strike-through on<br>Ps = 21: Double underline on<br>Ps = 22: Bold off<br>Ps = 23: Slant off<br>Ps = 24: Any underline off<br>Ps = 29: Strike through off<br>Ps = 53: Overline on<br>Ps = 55: Overline off<br>Ps = ?4: Superscript on<br>Ps = ?5: Subscript on<br>Ps = ?24: Script off |
| DECDLD | Download Font | `DCS parameter_string` `{ D . . . D ST` | See the *Programming Reference Manual* |

<a id="table-c-6"></a>
**Table C–6: Tabs** ([PDF page C–5](../LA75EUG1.pdf#page=115))

<a id="page-c-6"></a>

|  |  |  |  |
|---|---|---|---|
| DECCAVT | Clear All Horizontal Tabs | `ESC 2` | deprecated command |
| DECCAHT | Clear All Vertical Tabs | `ESC 4` | deprecated command |
| DECHTS | Horizontal Tab Set | `ESC 1` | deprecated command |
| DECSHTS | Set Horizontal Tab Stops | `CSI Pn ; . . . ; Pn u` | Pn = tab stop |
| DECSVTS | Set Vertical Tab Stops | `CSI Pn ; . . . ; Pn v` | Pn = tab stop |
| DECVTS | Vertical Tab Set | `ESC 3` | deprecated command |
| TBC | Tab Clear | `CSI Ps ; . . . ; Ps g` | Ps = 0: Clear horiz. tab at active position<br>Ps = 1: Clear vert. tab at active position<br>Ps = 2 or 3: Clear all horiz. tabs<br>Ps = 4: Clear all vert. tabs |

<a id="table-c-7"></a>
**Table C–7: Selecting character sets** ([PDF page C–6](../LA75EUG1.pdf#page=116))

<a id="page-c-7"></a>

|  |  |  |  |
|---|---|---|---|
| ASCEF | Announce Subset of Code Extension Facilities | `ESC SP L` `ESC SP M` `ESC SP N` | ASCII in G0 and GL.<br>ISO Latin-1 in G1 and GR.<br>Same as `ESC SP L`<br>ASCII in G0 and GL. |
| DECAUPSS | Assign User Preference Supplemental Set | `DCS Ps ! u` `D . . . D ST` | Ps = 0: 94-char. set<br>Ps = 1: 96-char. set<br>`D . . . D`: SCS designating sequence. |
| SS2 | Single Shift 2 | `ESC N` | Take the next character from G2 |
| SS3 | Single Shift 3 | `ESC O` | Take the next character from G3 |
| LS0 | Locking Shift 0 (or Shift In) | `SI` | Invoke G0 into GL |
| LS1 | Locking Shift 1 (or Shift Out) | `SO` | Invoke G1 into GL |
| LS2 | Locking Shift 2 | `ESC n` | Incoke G2 into GL |
| LS3 | Locking Shift 3 | `ESC o` | Invoke G3 into GL |
| LS1 | Locking Shift 1 Right | `ESC ~` | Invoke G1 into GR |
| LS2 | Locking Shift 1 Right | `ESC }` | Invoke G2 into GR |
| LS3 | Locking Shift 1 Right | `ESC \|` | Invoke G3 into GR |
| SCS | Select Character Set | `ESC I`1 `I`2 `F` | I1 = "`(`": Invoke 94-char. set into G0 I1 = "`)`": Invoke 94-char. set into G1 I1 = "`*`": Invoke 94-char. set into G2 I1 = "`+`": Invoke 94-char. set into G3 I1 = "`-`": Invoke 96-char. set into G1 I1 = "`.`": Invoke 96-char. set into G2 I1 = "`/`": Invoke 96-char. set into G3 I2 F = additional characters from Table C–11, at the end of this appendix. |

<a id="figure-c-1"></a>
**Figure C–1: Designating and Invoking Character Sets** ([PDF page C–7](../LA75EUG1.pdf#page=117))

1 LS0

![Figure C–1: Designating and Invoking Character Sets](images/page-117-1.png)

Invoking 3 SS2

"Invoking" Sequences 5 SS3

Locking Shift, 1 2 3 4 5 6 7 or LS3 Single Shift, 6 LS2R or Announcers

- or

  G0 G1 G2 G3 Announcer Sequences

![Figure on page C–7](images/page-117-2.png)

"Designating"

Sequences

(SCS)

or Announcers

Selecting

DECAUPSS

- Preference

- MLO-003976

<a id="table-c-8"></a>
**Table C–8: Character Sets Power-up Settings** ([PDF page C–7](../LA75EUG1.pdf#page=117))

<a id="page-c-8"></a>

| Character Set | Power-up Setting |
|---|---|
| G0 | Defined by Set-up feature "DEC 2" |

**Table C–8 (Cont.): Character Sets Power-up Settings** ([PDF page C–8](../LA75EUG1.pdf#page=118))

| Character Set | Power-up Setting |
|---|---|
| G1 | US ASCII |
| G2 and G3 | User Preference Character Set |
| GL | G0 |
| GR | G2 |
| User Preference Character Set | Defined by Set-up feature "DEC 3" |

<a id="table-c-9"></a>
**Table C–9: Reports** ([PDF page C–8](../LA75EUG1.pdf#page=118))

<a id="page-c-9"></a>

|  |  |  |  |
|---|---|---|---|
| DA | Device Attributes | `CSI c` | Request Device Attributes Report |
| DAR | Device Attributes Report | `CSI ? Ps1 ; Ps2` `; . . . ; Psn c` (printer to host) | Ps1 = 72<br>Ps2–Psn describe extensions. See the *Programming Supplement*. |
| DA2 | Secondary Device Attributes | `CSI > Ps c` | Ps must = 0 |
| DA2R | Secondary Device Attributes Report | `CSI > Ps1 ; Ps2 c` (printer to host) | Ps1 = 54<br>Ps2 = firmware revision x 10 |
| DECFSR | Font Status Report | `DCS 3 " { D . . . D ST` (printer to host) | D . . . D = type_style ( intended_pitch ; SGR_parameter) ; CR LF . . . |
| DECRFS | Request Font Status | `CSI Ps " {` | Ps must = 3 |
| DSR | Device Status Request | `CSI Ps n` | Ps = 0 or 5: Request extended DSR<br>Ps = ?2: Enable brief unsolicited reports, send extended report<br>Ps = ?3: Enable/send extended unsolicited reports |
| DSR | Device Status Report | Brief: `CSI Ps n` Extended: brief, followed by<br>`CSI Pn1 ; Pn2` `; . . . ; Pnn n` | Ps = 0: No errors<br>Ps = 3: Error<br>See the *Programming Supplement* for extended report |

<a id="table-c-10"></a>
**Table C–10: Miscellaneous** ([PDF page C–9](../LA75EUG1.pdf#page=119))

<a id="page-c-10"></a>

|  |  |  |  |
|---|---|---|---|
| DECSCL | Select Conformance Level | `CSI Ps1 " p` | Ps = 0: reset - native level<br>Ps = 71: reset - DEC PPL1<br>Ps = 72: reset - DEC PPL2 |
| DECSTR | Soft Terminal Reset | `CSI ! p` | Reset to initial state |
| RIS | Reset to Initial State | `ESC c` | Reset to initial state |
| DECIPEM | IBM Proprinter Emulation Mode | `CSI ? 58 h` `CSI ? 58 l` | Deprecated function |
| ROCS | Return from Other Coding System | `ESC % @` | Return to DEC PPL2 mode |
| SOCS | Select Other Coding System | `ESC % =` | IBM Proprinter Emulation |
| CRM | Control Representation Mode | `CSI 3 h` `CSI 3 l` | Print hex representation for all characters<br>Reset |
| DECASFC | Automatic Sheet Feeder Control | `CSI Ps ! v` | Ps = 0-98: Select ASF and Conditional Sheet Feed<br>Ps = 99: Manual feed |
| DECDEN | Printing Density Selection | `CSI Ps " z` | Ps = 0 or 1: Select draft<br>Ps = 2: Select letter quality<br>Ps = 3 or 4: Select near letter quality |
| DECUPM | Unidirectional Print Mode | `CSI ? 41 h` `CSI ? 41 l` | Set unidirectional print mode Reset unidirectional print mode |

**Table C–10 (Cont.): Miscellaneous** ([PDF page C–10](../LA75EUG1.pdf#page=120))

|  |  |  |  |
|---|---|---|---|
| SnC1R | C1 Transmit | `ESC SP 6` | Process 7-bit, drop 8th bit |
| /DEC*C1 | /Receive | `ESC SP 7` `ESC SP F` `ESC SP G` | Process 7-bit and 8-bit<br>Transmit 8-bit as 7-bit equivalents Transmit 8-bit (not supported) |
| DECBAR | Start or Stop Bar Coding | `CSI % SP 0` `CSI % @` | Start Barcode<br>Stop Barcode |
| DECSBCA | Select Bar Code Attributes | `CSI Ps1 ; Ps2 ;` `... Ps9 ' q` | Ps1 = 0 or 2, sets Code 39.<br>Ps2 = 9 or 18, sets the width of narrow bars and spaces in 1/720".<br>Ps3 = 180, quiet zone in 1/720" : .25" . Ps4 = 27 or 54, sets the width of wide bars and wide spaces in 1/720". Ps5 = 18 or 36, sets the inter character gap in 1/720".<br>Ps6 = 96, sets the height of bars 1/720" : .133".<br>Ps7 and Ps8 are ignored<br>Ps9 sets the human readable option : 0 or 1 for no human readable characters printed ; 2 for human readable characters printed. |

<a id="table-c-11"></a>
**Table C–11: SCS Final Characters** ([PDF page C–10](../LA75EUG1.pdf#page=120))

| Character Set | I2 F Designator Characters | Code |
|---|---|---|
| **94-Character Sets** |  |  |
| British<sup>1</sup> | A | 4/1 |
| ASCII | B | 4/2 |
| DEC Dutch<sup>1</sup> | 4 | 3/4 |
| DEC Finnish<sup>1</sup> | 5 | 3/5 |
| French<sup>1</sup> | R | 5/2 |
| DEC French-Canadian<sup>1</sup> | 9 | 3/9 |
| German<sup>1</sup> | K | 4/11 |
| DEC Hebrew Supplemental | "4 | 2/2, 3/4 |
| DEC 7-Bit Hebrew | %= | 2/5, 3/13 |
| ISO Italian<sup>1</sup> | Y | 5/9 |

<sup>1</sup> Those character sets are National Replacement Character (NRC) sets, see Table C–12.

<a id="page-c-11"></a>

**Table C–11 (Cont.): SCS Final Characters** ([PDF page C–11](../LA75EUG1.pdf#page=121))

| Character Set | I2 F Designator Characters | Code |
|---|---|---|
| Legal | %4 | 2/5, 3/4 |
| JIS Katakana | I | 4/9 |
| JIS Roman<sup>1</sup> | J | 4/10 |
| DEC Norwegian/Danish<sup>1</sup> | 6 | 3/6 |
| ISO Spanish<sup>1</sup> | Z | 5/10 |
| DEC Swedish<sup>1</sup> | 7 | 3/7 |
| DEC Swiss<sup>1</sup> | = | 3/13 |
| Norwegian/Danish<sup>1</sup> | ' | 6/0 |
| DEC Supplemental | %5 | 2/5, 3/5 |
| DEC Technical | > | 3/14 |
| DEC Special Graphics | 0 | 3/0 |
| DEC Portuguese<sup>1</sup> | %6 | 2/5, 3/6 |
| 7-Bit Turkish | %2 | 2/5, 3/2 |
| DEC 8-Bit Turkish Supplemental | %0 | 2/5, 3/0 |
| DEC 8-Bit Greek Supplemental | "? | 2/2, 3/15 |
| User Preference Supplemental | < | 3/12<sup>2</sup> |
| **96-Character Sets** |  |  |
| ISO Latin-1 Supplemental | A | 4/1 |
| ISO Latin-2 Supplemental<sup>3</sup> | B | 4/2 |
| ISO Latin-Greek Supplemental | F | 4/6 |
| ISO Latin-Hebrew Supplemental | H | 4/8 |
| ISO Latin/Cyrillic Supplemental<sup>3</sup> | L | 4/12 |
| ISO Latin-5 Supplemental | M | 4/13 |

<sup>1</sup> Those character sets are National Replacement Character (NRC) sets, see Table C–12.

<sup>2</sup> For compatibility with older devices, set the User Preference Supplemental character set to the DEC Supplemental character set. <sup>3</sup> Those character sets are supported by an optional cartridge.

<a id="page-c-12"></a>

<a id="figure-c-2"></a>
**Figure C–2: Standard 8-bit Code Table (Left Half)** ([PDF page C–12](../LA75EUG1.pdf#page=122))

**Standard Left**

![Figure C–2: Standard 8-bit Code Table (Left Half)](images/page-122-1.png)

<a id="page-c-13"></a>

<a id="figure-c-3"></a>
**Figure C–3: Standard 8-bit Code Table (Right Half)** ([PDF page C–13](../LA75EUG1.pdf#page=123))

**Standard Right**

![Figure C–3: Standard 8-bit Code Table (Right Half)](images/page-123-1.png)

<a id="page-c-14"></a>

The following tables provide the list the positions from the National Replacement Character (NRC) Sets which differ from the U.S. ASCII Character Set. All other positions of these NRC sets are the same as in the U.S. ASCII character set.

<a id="table-c-12"></a>
**Table C–12: National Replacement Character sets** ([PDF page C–14](../LA75EUG1.pdf#page=124))

|  |  |  |  |  |  |  |  |  |
|---|---|---|---|---|---|---|---|---|
|  |  |  |  | **National Replacement Character Sets** |  |  |  |  |
| **Location** | **US ASCII** | **British** | **DEC Finnish** | **French** | **DEC French- Canada** | **German** | **ISO Italian** | **JIS Roman** |

2/3 # £ £ £ 4/0 @ à à § § 5/11 [ Ä ° â Ä ° 5/12 n Ö ç ç Ö ç ¥ 5/13 ] Å § ê Ü é 5/14 ^ Ü î 6/0 ' é ô ù 7/11 { ä é é ä à 7/12 | ö ù ù ö ò 7/13 } å è è ü è 7/14 ~ ü trema û ß ì —

**National Replacement Character Sets**

**Location**

**DEC**

**US Norwegian- ISO DEC Norwegian- DEC DEC DEC ASCII Danish Spanish Swedish Danish Dutch Swiss Portuguese**

2/3 # £ £ ù 4/0 @ Ä § É 3/4 à 5/11 [ Æ ¡ Ä Æ ÿ é Ã 5/12 n Ø Ñ Ö Ø ½ ç Ç 5/13 ] Å ¿ Å Å | ê Õ 5/14 ^ Ü Ü î 5/15 _ è 6/0 ' ä é ô 7/11 { æ ° ä æ trema ä ã

<a id="page-c-15"></a>

**Table C–12 (Cont.): National Replacement Character sets** ([PDF page C–15](../LA75EUG1.pdf#page=125))

|  |  |  |  |  |  |  |  |  |
|---|---|---|---|---|---|---|---|---|
|  |  |  |  | **National Replacement Character Sets** |  |  |  |  |
| **Location** | **US ASCII** | **DEC Norwegian- Danish** | **ISO Spanish** | **DEC**<br>**Swedish** | **Norwegian- Danish** | **DEC Dutch** | **DEC Swiss** | **DEC Portuguese** |

7/12 | ø ñ ö ø f ö ç 7/13 } å ç å å ¼ ü õ 7/14 ~ ü ü ' û

<a id="page-c-16"></a>

<a id="figure-c-4"></a>
**Figure C–4: DEC Special Graphics Character Set** ([PDF page C–16](../LA75EUG1.pdf#page=126))

**DEC Special Graphics Character Set**

![Figure C–4: DEC Special Graphics Character Set](images/page-126-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal**

**A** 65 193 **Decimal**

41 C1 **Hex** MLO-003984

<a id="page-c-17"></a>

<a id="figure-c-5"></a>
**Figure C–5: DEC Technical Character Set** ([PDF page C–17](../LA75EUG1.pdf#page=127))

**DEC Technical Character Set**

![Figure C–5: DEC Technical Character Set](images/page-127-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal** 65 193 **Decimal** 41 C1 **Hex** MLO-003985

<a id="page-c-18"></a>

<a id="figure-c-6"></a>
**Figure C–6: ISO Latin-1 Supplemental Character Set** ([PDF page C–18](../LA75EUG1.pdf#page=128))

**ISO Latin-1 Supplemental Character Set**

![Figure C–6: ISO Latin-1 Supplemental Character Set](images/page-128-1.png)

**LEGEND GR**

12/1 **Column/Row** 301 **Octal**

**A** 193 **Decimal**

C1 **Hex** MLO-004000

<a id="page-c-19"></a>

<a id="figure-c-7"></a>
**Figure C–7: Legal Character Set** ([PDF page C–19](../LA75EUG1.pdf#page=129))

**Legal**

![Figure C–7: Legal Character Set](images/page-129-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal**

**A** 65 193 **Decimal**

41 C1 **Hex** MLO-003982

<a id="page-c-20"></a>

<a id="figure-c-8"></a>
**Figure C–8: DEC 7-bit Hebrew Character Set** ([PDF page C–20](../LA75EUG1.pdf#page=130))

**DEC 7-Bit Hebrew Character Set**

![Figure C–8: DEC 7-bit Hebrew Character Set](images/page-130-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal**

**A** 65 193 **Decimal**

41 C1 **Hex** MLO-004001

<a id="page-c-21"></a>

<a id="figure-c-9"></a>
**Figure C–9: DEC Hebrew Supplemental Character Set** ([PDF page C–21](../LA75EUG1.pdf#page=131))

**DEC Hebrew Supplemental Character Set**

![Figure C–9: DEC Hebrew Supplemental Character Set](images/page-131-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal** 65 193 **Decimal** 41 C1 **Hex** MLO-004002

<a id="page-c-22"></a>

<a id="figure-c-10"></a>
**Figure C–10: ISO Latin-Hebrew Supplemental Character Set** ([PDF page C–22](../LA75EUG1.pdf#page=132))

**ISO Latin-Hebrew Supplemental Character Set**

![Figure C–10: ISO Latin-Hebrew Supplemental Character Set](images/page-132-1.png)

**LEGEND GR**

12/1 **Column/Row** 301 **Octal** 193 **Decimal**

C1 **Hex** MLO-004003

<a id="page-c-23"></a>

<a id="figure-c-11"></a>
**Figure C–11: ISO Latin-Greek Supplemental Character Set** ([PDF page C–23](../LA75EUG1.pdf#page=133))

**ISO Latin-Greek Supplemental Character Set**

![Figure C–11: ISO Latin-Greek Supplemental Character Set](images/page-133-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal**

Α 65 193 **Decimal**

41 C1 **Hex** MLO-006610

<a id="page-c-24"></a>

<a id="figure-c-12"></a>
**Figure C–12: DEC Greek Supplemental Character Set** ([PDF page C–24](../LA75EUG1.pdf#page=134))

**DEC Greek Supplemental Character Set**

![Figure C–12: DEC Greek Supplemental Character Set](images/page-134-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal**

Α 65 193 **Decimal**

41 C1 **Hex** MLO-006607

<a id="page-c-25"></a>

<a id="figure-c-13"></a>
**Figure C–13: ISO Latin-5 Supplemental Character Set** ([PDF page C–25](../LA75EUG1.pdf#page=135))

**ISO Latin-5 Supplemental Character Set**

![Figure C–13: ISO Latin-5 Supplemental Character Set](images/page-135-1.png)

**LEGEND GR**

12/1 **Column/Row** 301 **Octal**

**A** 193 **Decimal**

C1 **Hex** MLO-006611

<a id="page-c-26"></a>

<a id="figure-c-14"></a>
**Figure C–14: DEC Turkish 7-bit Character Set** ([PDF page C–26](../LA75EUG1.pdf#page=136))

**DEC Turkish 7-bit Character Set**

![Figure C–14: DEC Turkish 7-bit Character Set](images/page-136-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal**

**A** 65 193 **Decimal**

41 C1 **Hex** MLO-006605

<a id="page-c-27"></a>

<a id="figure-c-15"></a>
**Figure C–15: DEC Turkish 8-bit Supplemental Character Set** ([PDF page C–27](../LA75EUG1.pdf#page=137))

**DEC Turkish 8-bit Supplemental Character Set**

![Figure C–15: DEC Turkish 8-bit Supplemental Character Set](images/page-137-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal**

**A** 65 193 **Decimal**

41 C1 **Hex** MLO-006606

<a id="page-c-28"></a>

<a id="figure-c-16"></a>
**Figure C–16: ISO Latin-Cyrillic Supplemental Character Set** ([PDF page C–28](../LA75EUG1.pdf#page=138))

**ISO Latin-Cyrillic Supplemental Character Set**

![Figure C–16: ISO Latin-Cyrillic Supplemental Character Set](images/page-138-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal**

C 65 193 **Decimal**

41 C1 **Hex** MLO-006609

<a id="page-c-29"></a>

<a id="figure-c-17"></a>
**Figure C–17: ISO Latin-2 Supplemental Character Set** ([PDF page C–29](../LA75EUG1.pdf#page=139))

**ISO Latin-2 Supplemental Character Set**

![Figure C–17: ISO Latin-2 Supplemental Character Set](images/page-139-1.png)

**LEGEND GL GR**

4/1 12/1 **Column/Row** 101 301 **Octal**

**A** 65 193 **Decimal**

41 C1 **Hex** MLO-006608

<a id="page-c-30"></a>

<a id="figure-c-18"></a>
**Figure C–18: JIS Katakana Character Set** ([PDF page C–30](../LA75EUG1.pdf#page=140))

**JIS Katakana**

![Figure C–18: JIS Katakana Character Set](images/page-140-1.png)

**LEGEND**

**GL GR** 4/1 12/1 **Column/Row** 101 301 **Octal** 65 193 **Decimal** 41 C1 **Hex** MLO-003983

<a id="page-d-1"></a>

---

[← Appendix B: Printing Control Characters](appendix-b-printing-control-characters.md) · [Contents](README.md) · [Appendix D: IBM Proprinter X24E Quick Reference →](appendix-d-ibm-proprinter-x24e-quick-reference.md)
